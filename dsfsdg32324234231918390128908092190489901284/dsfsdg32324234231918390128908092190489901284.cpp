#include <iostream>
#include <Windows.h>

using namespace std;

class String {
private:
    char* data;
    size_t length;

public:
    // Конструктор за замовчуванням
    String(const char* str = "") {
        if (str) {
            length = strlen(str);
            this->data = new char[length + 1];
            strcpy_s(this->data, length + 1, str);
        }
        else {
            length = 0;
            this->data = new char[1];
            this->data[0] = '\0';
        }
    }

    // Конструктор копіювання
    String(const String& other) {
        this->length = other.length;
        this->data = new char[length + 1];
        strcpy_s(this->data, length + 1, other.data);
    }

    // КОНСТРУКТОР ПЕРЕМІЩЕННЯ
    String(String&& other) noexcept {
        this->data = other.data;
        this->length = other.length;

        other.data = nullptr;
        other.length = 0;
    }

    // ОПЕРАТОР ПРИСВОЄННЯ З КОПІЮВАННЯМ
    String& operator=(const String& other) {
        if (this != &other) {
            delete[] this->data;

            this->length = other.length;
            this->data = new char[length + 1];
            strcpy_s(this->data, length + 1, other.data);
        }
        return *this;
    }

    // ОПЕРАТОР ПРИСВОЄННЯ З ПЕРЕМІЩЕННЯМ
    String& operator=(String&& other) noexcept {
        if (this != &other) {
            delete[] this->data;

            this->data = other.data;
            this->length = other.length;

            other.data = nullptr;
            other.length = 0;
        }
        return *this;
    }

    // Геттер
    const char* GetData() const {
        return this->data ? this->data : "";
    }

    size_t GetLength() const {
        return this->length;
    }

    // Сеттер
    void SetData(const char* str) {
        delete[] this->data;

        if (str) {
            length = strlen(str);
            this->data = new char[length + 1];
            strcpy_s(this->data, length + 1, str);
        }
        else {
            length = 0;
            this->data = new char[1];
            this->data[0] = '\0';
        }
    }

    // Оператор складання рядків
    String operator+(const String& right) {
        size_t newLength = this->length + right.length;
        char* newData = new char[newLength + 1];

        strcpy_s(newData, newLength + 1, this->data);
        strcat_s(newData, newLength + 1, right.data);

        String result(newData);
        delete[] newData;
        return result;
    }

    friend void printString(const String& str);

    // Деструктор
    ~String() {
        delete[] this->data;
    }
};

void printString(const String& str) {
    cout << "Рядок: " << str.data << endl;
}

// Функція для демонстрації переміщення
String createString(const char* text) {
    return String(text);
}

int main() {
    SetConsoleOutputCP(1251);

    String s1("Привіт");
    String s2("Світ");

    cout << "=== Тестування класу String ===" << endl;

    // Конструктор копіювання
    String s3(s1);
    cout << "s3 (копія s1): " << s3.GetData() << endl;

    // Конструктор переміщення (через функцію)
    String s4 = createString("Тест переміщення");
    cout << "s4 (переміщення): " << s4.GetData() << endl;

    // Оператор присвоєння з копіюванням
    s2 = s1;
    cout << "s2 (присвоєння копіювання): " << s2.GetData() << endl;

    // Оператор присвоєння з переміщенням
    s1 = String("Новий рядок");
    cout << "s1 (присвоєння переміщення): " << s1.GetData() << endl;

    // Тестування складання
    String s5 = s1 + s2;
    cout << "s5 (s1 + s2): " << s5.GetData() << endl;

    // Використання friend функції
    printString(s5);

    return 0;
}