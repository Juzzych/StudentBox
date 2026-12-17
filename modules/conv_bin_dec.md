 Модуль 3: Перевод чисел 2 <-> 10

- Ответственный: Литорович В.П.
- Спринт: Release1
- Ветка: feature/bin-dec

## Реализация (`lab8/lab8.cpp`)

```cpp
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
    } else if (mode == 2) {
        long long n = 0;
        if (!readLongLong("Неотрицательное десятичное число: ", n) || n < 0) {
            cout << "Ошибка: введите целое число >= 0.\n";
            return;
        }
        cout << "Двоичное значение: " << toBase(static_cast<unsigned long long>(n), 2) << '\n';
    } else {
        cout << "Ошибка: выберите 1 или 2.\n";
    }
}
```
