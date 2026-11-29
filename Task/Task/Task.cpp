#include <iostream>
#include <cstring>
#include <compare>
#include <stdexcept>
#include <windows.h>

class MyString {
private:
    char* data;
    size_t length;

public:
    MyString(const char* text = "") {
        length = std::strlen(text);
        data = new char[length + 1];
        std::strcpy(data, text);
    }

    MyString(const MyString& other) {
        length = other.length;
        data = new char[length + 1];
        std::strcpy(data, other.data);
    }

    MyString& operator=(const MyString& other) {
        if (this != &other) {
            char* newData = new char[other.length + 1];
            std::strcpy(newData, other.data);
            delete[] data;
            data = newData;
            length = other.length;
        }
        return *this;
    }

    ~MyString() {
        delete[] data;
    }

    bool operator==(const MyString& other) const {
        return std::strcmp(data, other.data) == 0;
    }

    bool operator!=(const MyString& other) const {
        return !(*this == other);
    }

    std::strong_ordering operator<=>(const MyString& other) const {
        int result = std::strcmp(data, other.data);
        if (result < 0) return std::strong_ordering::less;
        if (result > 0) return std::strong_ordering::greater;
        return std::strong_ordering::equal;
    }

    char& operator[](size_t index) {
        if (index >= length) throw std::out_of_range("Index out of range");
        return data[index];
    }

    const char& operator[](size_t index) const {
        if (index >= length) throw std::out_of_range("Index out of range");
        return data[index];
    }

    friend std::ostream& operator<<(std::ostream& output, const MyString& text) {
        output << text.data;
        return output;
    }
};

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    MyString first("hello");
    MyString second("world");

    std::cout << "Первый текст: " << first << '\n';
    std::cout << "Второй текст: " << second << '\n';
    std::cout << "Первый символ: " << first[0] << '\n';
    std::cout << "Строки равны: " << (first == second) << '\n';
    std::cout << "Строки не равны: " << (first != second) << '\n';

    if (first < second) {
        std::cout << "Первая строка меньше второй\n";
    } else if (first > second) {
        std::cout << "Первая строка больше второй\n";
    } else {
        std::cout << "Строки равны\n";
    }

    return 0;
}
