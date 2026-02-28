#include <iostream>
#include <string>
#include <algorithm>
#include <utility>

class big_integer {
private:
    std::string digits_;

public:

    big_integer(const std::string& str = "0") : digits_(str) {}


    big_integer(const big_integer& other) : digits_(other.digits_) {
        std::cout << "copy constructor\n";
    }


    big_integer(big_integer&& other) noexcept : digits_(std::move(other.digits_)) {
        std::cout << "move constructor\n";
    }


    big_integer& operator=(const big_integer& other) {
        if (this != &other) {
            digits_ = other.digits_;
            std::cout << "copy assignment\n";
        }
        return *this;
    }


    big_integer& operator=(big_integer&& other) noexcept {
        if (this != &other) {
            digits_ = std::move(other.digits_);
            std::cout << "move assignment\n";
        }
        return *this;
    }


    big_integer operator+(const big_integer& other) const {
        const std::string& a = digits_;
        const std::string& b = other.digits_;

        std::string result;
        int carry = 0;
        int i = static_cast<int>(a.size()) - 1;
        int j = static_cast<int>(b.size()) - 1;


        while (i >= 0 || j >= 0 || carry > 0) {
            int sum = carry;
            if (i >= 0) {
                sum += a[i] - '0';
                i--;
            }
            if (j >= 0) {
                sum += b[j] - '0';
                j--;
            }
            carry = sum / 10;
            result += static_cast<char>('0' + sum % 10);
        }


        std::reverse(result.begin(), result.end());
        return big_integer(result);
    }


    big_integer operator*(long long multiplier) const {
        if (multiplier == 0) {
            return big_integer("0");
        }

        bool negative = multiplier < 0;
        if (negative) {
            multiplier = -multiplier;
        }

        const std::string& a = digits_;
        std::string result;
        long long carry = 0;


        for (int i = static_cast<int>(a.size()) - 1; i >= 0 || carry > 0; i--) {
            long long product = carry;
            if (i >= 0) {
                product += static_cast<long long>(a[i] - '0') * multiplier;
            }
            carry = product / 10;
            result += static_cast<char>('0' + product % 10);
        }


        std::reverse(result.begin(), result.end());

        if (negative) {
            result = "-" + result;
        }

        return big_integer(result);
    }


    friend std::ostream& operator<<(std::ostream& os, const big_integer& num) {
        os << num.digits_;
        return os;
    }


    const std::string& to_string() const {
        return digits_;
    }
};


big_integer operator*(long long multiplier, const big_integer& num) {
    return num * multiplier;
}



int main() {
    std::cout << "=== Сложение ===" << std::endl;
    auto number1 = big_integer("114575");
    auto number2 = big_integer("78524");
    auto result = number1 + number2;
    std::cout << number1 << " + " << number2 << " = " << result << std::endl;

    std::cout << "\n=== Умножение на число ===" << std::endl;
    auto number3 = big_integer("999999999999999999");
    auto result2 = number3 * 9;
    std::cout << number3 << " * 9 = " << result2 << std::endl;

    std::cout << "\n=== Сложение больших чисел ===" << std::endl;
    auto a = big_integer("99999999999999999999999999999");
    auto b = big_integer("1");
    auto c = a + b;
    std::cout << a << " + " << b << " = " << c << std::endl;

    std::cout << "\n=== Перемещение ===" << std::endl;
    auto moved = std::move(result);
    std::cout << "moved = " << moved << std::endl;

    std::cout << "\n=== Перемещающее присваивание ===" << std::endl;
    big_integer target("0");
    target = std::move(moved);
    std::cout << "target = " << target << std::endl;

    return 0;
}
