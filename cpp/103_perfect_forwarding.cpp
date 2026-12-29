#include <iostream>
#include <utility>

// Overloaded target functions
void process(int& x) {
    std::cout << "Lvalue reference: " << x << '\n';
}

void process(const int& x) {
    std::cout << "Const lvalue reference: " << x << '\n';
}

void process(int&& x) {
    std::cout << "Rvalue reference: " << x << '\n';
}

// Wrapper template using perfect forwarding
template <typename T>
void wrapper(T&& arg) {
    // Without std::forward, 'arg' has a name, so it is always treated as an lvalue.
    // std::forward restores its original lvalue or rvalue category.
    process(std::forward<T>(arg));
}

int main() {
    int a = 10;
    const int b = 20;

    wrapper(a);            // Calls process(int&)
    wrapper(b);            // Calls process(const int&)
    wrapper(30);           // Calls process(int&&)
    wrapper(std::move(a)); // Calls process(int&&)
}

