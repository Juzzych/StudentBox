**# Модуль 5: Шифр Цезаря (ключ 1-25)

- Ответственный: Глазков Я.Н.
- Спринт: Release1
- Ветка: feature/caesar

## Реализация (`lab8/lab8.cpp`)

```cpp
string caesarTransform(const string& text, int key, bool decrypt) {
    int shift = decrypt ? (26 - key) : key;
    string out = text;
    for (char& ch : out) {
        if (ch >= 'A' && ch <= 'Z') {
            ch = static_cast<char>('A' + (ch - 'A' + shift) % 26);
        } else if (ch >= 'a' && ch <= 'z') {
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
```
**
