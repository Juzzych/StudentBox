# Модуль 2: Калькулятор строк

- Ответственный: Ященя О.А.
- Спринт: Release1
- Ветка: feature/str-calc

## Реализация (`lab8/lab8.cpp`)

```cpp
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
    } else if (mode == 2) {
        string s, sub;
        cout << "Строка: ";
        getline(cin, s);
        cout << "Подстрока: ";
        getline(cin, sub);
        size_t pos = sub.empty() ? string::npos : s.find(sub);
        if (pos == string::npos) cout << "Подстрока не найдена.\n";
        else cout << "Найдена на позиции: " << pos << '\n';
    } else if (mode == 3) {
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
    } else if (mode == 4) {
        string s;
        cout << "Строка: ";
        getline(cin, s);
        cout << "Количество гласных: " << countVowels(s) << '\n';
    } else {
        cout << "Ошибка: выберите режим от 1 до 4.\n";
    }
}
```
