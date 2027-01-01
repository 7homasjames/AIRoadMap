// Compilation, stack and heap: the mental model, made visible.
//
// Compile:  g++ -std=c++17 -Wall -Wextra -pedantic 01-memory-model.cpp -o memory_model
//
// See each build stage separately:
//   g++ -E file.cpp -o file.ii    preprocess: headers and macros expanded
//   g++ -S file.cpp -o file.s     compile:    C++ -> assembly
//   g++ -c file.cpp -o file.o     assemble:   -> machine code, not yet linked
//   g++ file.o -o program         link:       + libraries -> executable
//
// Leaks and the unique_ptr fix are in stack_vs_heap.cpp.

#include <iostream>

struct Traced {
    const char* name;
    explicit Traced(const char* n) : name(n) { std::cout << "    + " << name << " created\n"; }
    ~Traced() { std::cout << "    - " << name << " destroyed\n"; }
};

// 1. Each call gets its own frame, so each call has its own `local`.
void nested(int depth) {
    int local = depth;
    std::cout << "    depth " << depth << ": &local = " << &local << "\n";
    if (depth < 3) nested(depth + 1);
}

// 2. Locals are destroyed when the function returns, in reverse order.
void calculate() {
    Traced x("x");
    Traced y("y");
    std::cout << "    calculate() is about to return\n";
}

// 3. The pointer and the object it points to are two separate things.
void pointerVersusObject() {
    Traced* p = new Traced("heap object");
    std::cout << "    &p = " << &p << "  (where the pointer itself lives)\n";
    std::cout << "     p = " << p << "  (the address it holds)\n";

    delete p;  // ends the OBJECT's lifetime
    std::cout << "    after delete: p is still a variable, so it can be reassigned\n";
    p = nullptr;
    std::cout << "    p == nullptr: " << std::boolalpha << (p == nullptr) << "\n";
}  // p itself goes away here

// 4. A heap object can outlive the function that made it. The caller must delete it.
Traced* makeOnHeap() {
    Traced* p = new Traced("returned object");
    return p;
}

// The broken version: the local dies at the return, so the caller would get a
// dangling pointer. Left commented out because using it is undefined behaviour.
//
// int* dangling() {
//     int local = 10;
//     return &local;   // GCC: warning: address of local variable 'local' returned
// }

int main() {
    std::cout << "1. One frame per call\n";
    nested(1);

    std::cout << "\n2. Locals die when the function returns\n";
    calculate();
    std::cout << "    back in main\n";

    std::cout << "\n3. Pointer versus object\n";
    pointerVersusObject();

    std::cout << "\n4. A heap object outlives its creator\n";
    Traced* q = makeOnHeap();
    std::cout << "    makeOnHeap() has returned, and " << q->name << " is still alive\n";
    delete q;
}
