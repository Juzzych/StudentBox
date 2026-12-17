#include <windows.h>
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <iostream>
#include <limits>
#include <string>

using namespace std;

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool readLongLong(const string& prompt, long long& value) {
    cout << prompt;
    if (!(cin >> value)) {
        clearInput();
        return false;
    }
    clearInput();
    return true;
}

string toBase(unsigned long long n, unsigned base) {
    if (n == 0) return "0";
    const string digits = "0123456789ABCDEF";
    string out;
    while (n > 0) {
        out.push_back(digits[n % base]);
        n /= base;
    }
    reverse(out.begin(), out.end());
    return out;
}

void runIntCalculator() {
    long long a = 0, b = 0;
    char op = '+';
    if (!readLongLong("Введите первое целое число: ", a)) {
        cout << "Ошибка: ожидалось целое число.\n";
        return;
    }
    cout << "Введите операцию (+, -, *, /): ";
    if (!(cin >> op)) {
        clearInput();
        cout << "Ошибка ввода операции.\n";
        return;
    }
    clearInput();
    if (!readLongLong("Введите второе целое число: ", b)) {
        cout << "Ошибка: ожидалось целое число.\n";
        return;
    }
    switch (op) {
    case '+': cout << "Результат: " << (a + b) << '\n'; break;
    case '-': cout << "Результат: " << (a - b) << '\n'; break;
    case '*': cout << "Результат: " << (a * b) << '\n'; break;
    case '/':
        if (b == 0) cout << "Ошибка: деление на ноль запрещено.\n";
        else cout << "Результат: " << (a / b) << '\n';
        break;
    default:
        cout << "Ошибка: неизвестная операция.\n";
    }
}

size_t countVowels(const string& s) {
    const string latin = "aeiouyAEIOUY";
    size_t count = 0;
    for (unsigned char ch : s) {
        if (latin.find(static_cast<char>(ch)) != string::npos) ++count;
    }
    const string utf8Vowels[] = {
        "а","е","ё","и","о","у","ы","э","ю","я",
        "А","Е","Ё","И","О","У","Ы","Э","Ю","Я"
    };
    for (const string& v : utf8Vowels) {
        size_t pos = 0;
        while ((pos = s.find(v, pos)) != string::npos) {
            ++count;
            pos += v.size();
        }
    }
    return count;
}

void runStringCalculator() {
    cout << "1 - Сравнить строки\n"
        << "2 - Найти подстроку\n"
        << "3 - Заменить подстроку\n"
        << "4 - Посчитать гласные\n"
        << "Выбор: ";
    long long mode = 0;
    if (!readLongLong("", mode)) {
        cout << "Ошибка ввода режима.\n";
        return;
    }
    if (mode == 1) {
        string s1, s2;
        cout << "Строка 1: ";
        getline(cin, s1);
        cout << "Строка 2: ";
        getline(cin, s2);
        cout << (s1 == s2 ? "Строки равны.\n" : "Строки различаются.\n");
    }
    else if (mode == 2) {
        string s, sub;
        cout << "Строка: ";
        getline(cin, s);
        cout << "Подстрока: ";
        getline(cin, sub);
        size_t pos = sub.empty() ? string::npos : s.find(sub);
        if (pos == string::npos) cout << "Подстрока не найдена.\n";
        else cout << "Найдена на позиции: " << pos << '\n';
    }
    else if (mode == 3) {
        string s, from, to;
        cout << "Исходная строка: ";
        getline(cin, s);
        cout << "Что заменить: ";
        getline(cin, from);
        cout << "На что заменить: ";
        getline(cin, to);
        if (from.empty()) {
            cout << "Ошибка: пустая искомая подстрока.\n";
            return;
        }
        size_t pos = 0;
        while ((pos = s.find(from, pos)) != string::npos) {
            s.replace(pos, from.size(), to);
            pos += to.size();
        }
        cout << "Результат: " << s << '\n';
    }
    else if (mode == 4) {
        string s;
        cout << "Строка: ";
        getline(cin, s);
        cout << "Количество гласных: " << countVowels(s) << '\n';
    }
    else {
        cout << "Ошибка: выберите режим от 1 до 4.\n";
    }
}

void runBinDecConverter() {
    long long mode = 0;
    if (!readLongLong("1 - Из 2 в 10, 2 - Из 10 в 2: ", mode)) {
        cout << "Ошибка ввода.\n";
        return;
    }
    if (mode == 1) {
        string bits;
        cout << "Двоичное число: ";
        getline(cin, bits);
        if (bits.empty()) {
            cout << "Ошибка: пустой ввод.\n";
            return;
        }
        unsigned long long result = 0;
        for (char c : bits) {
            if (c != '0' && c != '1') {
                cout << "Ошибка: допустимы только символы 0 и 1.\n";
                return;
            }
            result = result * 2 + static_cast<unsigned long long>(c - '0');
        }
        cout << "Десятичное значение: " << result << '\n';
    }
    else if (mode == 2) {
        long long n = 0;
        if (!readLongLong("Неотрицательное десятичное число: ", n) || n < 0) {
            cout << "Ошибка: введите целое число >= 0.\n";
            return;
        }
        cout << "Двоичное значение: " << toBase(static_cast<unsigned long long>(n), 2) << '\n';
    }
    else {
        cout << "Ошибка: выберите 1 или 2.\n";
    }
}

void runAllBases() {
    long long n = 0;
    if (!readLongLong("Введите неотрицательное целое число: ", n) || n < 0) {
        cout << "Ошибка: введите целое число >= 0.\n";
        return;
    }
    unsigned long long u = static_cast<unsigned long long>(n);
    cout << "BIN (2):  " << toBase(u, 2) << '\n'
        << "OCT (8):  " << toBase(u, 8) << '\n'
        << "DEC (10): " << u << '\n'
        << "HEX (16): " << toBase(u, 16) << '\n';
}

string caesarTransform(const string& text, int key, bool decrypt) {
    int shift = decrypt ? (26 - key) : key;
    string out = text;
    for (char& ch : out) {
        if (ch >= 'A' && ch <= 'Z') {
            ch = static_cast<char>('A' + (ch - 'A' + shift) % 26);
        }
        else if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>('a' + (ch - 'a' + shift) % 26);
        }
    }
    return out;
}

void runCaesar() {
    long long mode = 0, key = 0;
    if (!readLongLong("1 - Шифрование, 2 - Дешифрование: ", mode) || (mode != 1 && mode != 2)) {
        cout << "Ошибка: выберите 1 или 2.\n";
        return;
    }
    if (!readLongLong("Ключ (1..25): ", key) || key < 1 || key > 25) {
        cout << "Ошибка: ключ должен быть целым числом от 1 до 25.\n";
        return;
    }
    string text;
    cout << "Текст (латиница A-Z): ";
    getline(cin, text);
    cout << "Результат: " << caesarTransform(text, static_cast<int>(key), mode == 2) << '\n';
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    while (true) {
        cout << "\n=== StudentBox (Release1) ===\n"
            << "1 - Калькулятор целых чисел\n"
            << "2 - Калькулятор строк\n"
            << "3 - Перевод 2 <-> 10\n"
            << "4 - Число в 2, 8, 10 и 16 системах\n"
            << "5 - Шифр Цезаря\n"
            << "0 - Выход\n";
        long long choice = -1;
        if (!readLongLong("Пункт меню: ", choice)) {
            cout << "Ошибка: введите номер пункта.\n";
            continue;
        }
        switch (choice) {
        case 1: runIntCalculator(); break;
        case 2: runStringCalculator(); break;
        case 3: runBinDecConverter(); break;
        case 4: runAllBases(); break;
        case 5: runCaesar(); break;
        case 0: return 0;
        default: cout << "Нет такого пункта меню.\n";
        }
    }
}
