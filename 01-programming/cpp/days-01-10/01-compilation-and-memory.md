# Compilation Model, Stack & Heap

Phase 1 · C++ Foundations · Day 5 of 177 · Revised 2027-01-01

**Code:** [`01-memory-model.cpp`](01-memory-model.cpp) (frames, pointer vs object) · [`stack_vs_heap.cpp`](stack_vs_heap.cpp) (leak, and the `unique_ptr` fix)

> **The one idea:** C++ is translated into machine instructions *before* it runs, and every object it creates has a *lifetime*. A local's lifetime is tied to its scope, so it ends automatically. A `new` object's lifetime is tied to nothing, so your code has to end it.

---

## Revise in 10 minutes: rebuild it from scratch

Cover the answers. Each question follows from the one before it.

<details>
<summary><b>1.</b> You write <code>int x = 10;</code>. Why can't the processor run that directly?</summary>

It only executes machine instructions: move this value there, add these, jump here. `int`, `main()` and `return` are C++ ideas. Something has to translate them, and that is **compilation**.
</details>

<details>
<summary><b>2.</b> What are the stages between <code>main.cpp</code> and an executable?</summary>

**Preprocess** (expand `#include` and macros) → **compile** (check and optimise the C++, produce assembly) → **assemble** (machine code in an object file) → **link** (join object files and libraries into an executable).

These are logical stages. A compiler may go straight to object code without writing an assembly file.
</details>

<details>
<summary><b>3.</b> The program is running and a function is called. Where do its locals go?</summary>

Typically into a **stack frame**: a temporary workspace for that one call. Call the function three times recursively and you get three frames, each with its own copy of the locals.
</details>

<details>
<summary><b>4.</b> What happens to those locals when the function returns?</summary>

Their lifetimes end and they are destroyed, in reverse order of creation. The frame's space is then free for the next call. Nothing moves to the heap.
</details>

<details>
<summary><b>5.</b> So what if an object has to outlive the function that made it?</summary>

A plain local can't do that. `new` creates an object on the **heap**, whose lifetime isn't tied to any scope. (Returning by *value* also works and is usually better. It hands the caller its own object.)
</details>

<details>
<summary><b>6.</b> In <code>int* p = new int(10);</code>, how many objects are there, and where?</summary>

**Two.** `p` is a local pointer variable, typically in the stack frame. The `int` holding 10 is on the heap. `p` only stores its address.
</details>

<details>
<summary><b>7.</b> Then what exactly does <code>delete p;</code> delete?</summary>

The **object `p` points to**, not `p`. The heap `int`'s lifetime ends and its memory is released. `p` still exists until its own scope ends, but the address in it is no longer usable.
</details>

<details>
<summary><b>8.</b> What goes wrong if the object and the pointer don't end together?</summary>

- **Pointer gone, object still there:** nobody can `delete` it any more. That's a **leak**.
- **Object gone, pointer still there:** a **dangling pointer**. Using it is undefined behaviour.

Two ways to get a dangling pointer: use `p` after `delete p`, or return the address of a local.
</details>

<details>
<summary><b>9.</b> What would fix both at once?</summary>

Tie the heap object's lifetime to a local that deletes it automatically when its scope ends. That's **RAII**, and `std::unique_ptr` is the standard tool for it.
</details>

---

## 1. What is it?

- **Compilation:** translating source code into machine instructions ahead of time.
- **Stack:** memory used for function calls. Each call gets a frame, released when it returns.
- **Heap:** memory for objects created with `new`, which live until `delete`.
- **Lifetime:** the period during which an object exists and may be used.

## 2. Why does it exist?

- **Compilation:** translating once, before running, lets the optimiser do its work up front, and nothing has to be interpreted while the program runs.
- **Two kinds of memory:** most data is needed only while a function runs, so automatic cleanup is ideal. Some data must outlive its creator, or has a size known only at run time.

## 3. What problem does it solve?

Running human-readable code at full machine speed, with free cleanup in the common case and direct control over lifetime when you need it.

## 4. How does it work?

### The pipeline

| Stage | Command | What it does |
|---|---|---|
| Preprocess | `g++ -E` | Pastes in headers, expands macros |
| Compile | `g++ -S` | C++ → assembly |
| Assemble | `g++ -c` | → machine code (`.o`), references to other files unresolved |
| Link | `g++ file.o` | Resolves those references, adds libraries → executable |

### Pointer versus object

```
 Stack frame                          Heap
┌──────────────────────┐             ┌──────────────────────┐
│ p  (at 0x1c64bffc48) │             │ object               │
│ holds 0x1e5dc951260 ─┼───────────> │ at 0x1e5dc951260     │
└──────────────────────┘             └──────────────────────┘
 goes away when the scope ends        goes away at `delete p`
```

Those are real addresses from one run. They change each time.

### Two corrections worth remembering

- **"Python's garbage collector handles all memory the same way" is wrong.** CPython mainly uses *reference counting*: an object is normally freed when its last reference goes. A separate cyclic collector handles objects that refer to each other. The real difference is who manages lifetimes: Python does it for you, and C++ gives you control.
- **"Locals live on the stack" is the usual case, not a guarantee.** The C++ standard defines *lifetime* and *storage duration*. The compiler decides where a value physically goes, and it may use a register or remove the variable. Section 7 shows that happening.

## 5. Mathematical foundation

N/A. The relevant reasoning is about cost: reserving a frame is one subtraction on the stack pointer, however many locals there are. A heap allocation has to find and track a free block.

## 6. Minimal implementation

[`01-memory-model.cpp`](01-memory-model.cpp), compiled with `-std=c++17 -Wall -Wextra -pedantic`, no warnings. What it showed:

| Experiment | Result |
|---|---|
| `&local` at recursion depth 1, 2, 3 | `…fc6c`, `…fc2c`, `…fbec`: a separate variable per call, 64 bytes apart, going **down** |
| Two locals, `x` then `y` | `y` destroyed first, then `x`, before `main` continues |
| `&p` versus `p` | Two very different addresses: the pointer and the object are in different regions |
| After `delete p` | Object destroyed, but `p` could still be set to `nullptr` |
| Object made with `new` and returned | Still alive after its creator returned |

## 7. Example: watching the stages

Measured with GCC 16.1 (MinGW-w64):

| | `int main() { int x = 10; return 0; }` | `01-memory-model.cpp` |
|---|---|---|
| Source | 4 lines | 76 lines |
| After preprocessing | 8 lines | **35,784 lines** |
| Assembly | 23 lines | 701 lines |
| Object file | 768 bytes | 7,991 bytes |
| Executable | 60,473 bytes | 67,143 bytes |

`#include <iostream>` accounts for nearly all of those 35,784 lines. The small program's executable is far bigger than its object file because linking adds startup and library code.

**Where did `x` go?** The same 4-line program, unoptimised and optimised:

```asm
; -O0                                 ; -O2
mov  DWORD PTR -4[rbp], 10            ; (no trace of x)
mov  eax, 0                           xor  eax, eax
```

At `-O0`, `x` has a slot in the frame. At `-O2` nothing uses it, so it has no storage at all.

**Returning a local's address.** GCC catches the simple case:

```
warning: address of local variable 'local' returned [-Wreturn-local-addr]
```

## 8. Trade-offs and limitations

| | Stack | Heap |
|---|---|---|
| Cleanup | Automatic, at the end of scope | Yours, exactly once |
| Cost to allocate | Almost nothing | Allocator has to find and track a block |
| Size | Small (typically 1–8 MB) | Limited by available memory |
| Lifetime | Tied to scope | Until `delete` |
| Typical bug | Stack overflow, returning a local's address | Leak, double delete, use after free |

Default to locals and return by value. Use the heap when lifetime or size demands it, and then through a smart pointer.

## 9. Where is it used?

- **`std::vector` and `std::string`:** the object itself can be a local, while its elements are usually on the heap.
- **CUDA (Phase 6):** `cudaMalloc` / `cudaFree` is the same manual pairing, on the GPU.
- **Inference engines:** they control allocation closely, because allocating inside hot loops is slow.

## 10. My explanation

*(Write this yourself, without looking. Cover: why compilation happens, what a stack frame represents, pointer vs object, why heap objects need lifetime management, and what a dangling pointer is.)*

**What confused me:**

**My own example:**

## 11. Progress level

- [ ] 0 — Unfamiliar
- [x] 1 — Familiar *(the lesson's suggested level until section 10 can be written from memory)*
- [ ] 2 — Working knowledge
- [ ] 3 — Deep understanding
- [ ] 4 — Advanced

---

## Completion checklist

- [x] Each build stage run and measured
- [x] Stack frames, pointer vs object, and destruction order shown in code
- [ ] The 9 questions above answered without looking
- [ ] Section 10 in your own words

## Next milestone

Pointers, references, RAII and smart pointers: the tools that handle question 9 for you.
