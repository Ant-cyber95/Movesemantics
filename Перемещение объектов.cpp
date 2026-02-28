#include <iostream>
#include <vector>
#include <string>
#include <utility>

template <typename T>
void move_vectors(std::vector<T>& from, std::vector<T>& to) {
    to = std::move(from);
}

template <typename T>
void print_vector(const std::string& name, const std::vector<T>& vec) {
    std::cout << name << " (size=" << vec.size() << "): ";
    if (vec.empty()) {
        std::cout << "[пусто]";
    }
    for (const auto& elem : vec) {
        std::cout << "\"" << elem << "\" ";
    }
    std::cout << std::endl;
}

int main() {
    std::vector<std::string> one = { "test_string1", "test_string2" };
    std::vector<std::string> two;

    std::cout << "=== До перемещения ===" << std::endl;
    print_vector("one", one);
    print_vector("two", two);

    move_vectors(one, two);

    std::cout << "\n=== После перемещения ===" << std::endl;
    print_vector("one", one);
    print_vector("two", two);

    return 0;
}
