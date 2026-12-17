# Модуль 1: Калькулятор целых чисел

- Ответственный: Ошмяна М.В.
- Спринт: Release1
- Ветка: feature/int-calc

## Реализация (`lab8/lab8.cpp`)

```cpp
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
```
