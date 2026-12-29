#include <iostream>
#include <vector>
#include <list>

// cpp14 way
template <typename T>
static void print14(const T& col) {
    for (const auto& elem : col) {
        std::cout << elem << ' ';
    }
    std::cout << '\n';
}

// cpp20 way
static void print20(const auto& col) {
    for (const auto& elem : col) {
        std::cout << elem << ' ';
    }
    std::cout << '\n';
}

int main() {
    // pre-cpp17 need specific type
    std::vector<int> vecA{ 0, 3, 4, 5 };
    std::list<int> lstA{ 3, 6, 7, 8 };

    // cpp17 don't need to qualify container with type
    std::vector vecB{ 6, 7, 2, 4 };

    print14(vecA);
    print14(lstA);
    print14(vecB);
    print20(vecA);
    print20(lstA);
}

