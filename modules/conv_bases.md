# Модуль 4: Системы счисления 2, 8, 10, 16

- Ответственный: Телешов И.И.
- Спринт: Release1
- Ветка: feature/num-systems

## Реализация (`lab8/lab8.cpp`)

```cpp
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
```
