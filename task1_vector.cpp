#include <windows.h>
#include <iostream>
#include <vector>
using namespace std;

class Vec {
public:
    int lo, hi;          // границы индексов
    vector<int> a;       // элементы

    // Конструктор: задаём границы и заполняем нулями
    Vec(int low, int high) {
        lo = low;
        hi = high;
        a.resize(hi - lo + 1);
        for (int i = 0; i < a.size(); i++) a[i] = 0;
    }

    // Обращение к элементу с проверкой границ
    int& operator[](int i) {
        if (i < lo || i > hi) {
            cout << "Ошибка: индекс " << i << " вне границ [" << lo << ", " << hi << "]!\n";
            exit(1); // как в исходном примере — программа завершается
        }
        return a[i - lo];
    }

    // Вывод всего вектора
    void print() {
        for (int i = 0; i < a.size(); i++) cout << a[i] << " ";
        cout << "\n";
    }

    // Сложение
    Vec operator+(Vec v) {
        if (lo != v.lo || hi != v.hi) {
            cout << "Ошибка: границы индексов не совпадают!\n";
            exit(1);
        }
        Vec res(lo, hi);
        for (int i = 0; i < a.size(); i++) res.a[i] = a[i] + v.a[i];
        return res;
    }

    // Вычитание
    Vec operator-(Vec v) {
        if (lo != v.lo || hi != v.hi) {
            cout << "Ошибка: границы индексов не совпадают!\n";
            exit(1);
        }
        Vec res(lo, hi);
        for (int i = 0; i < a.size(); i++) res.a[i] = a[i] - v.a[i];
        return res;
    }

    // Умножение на число
    Vec operator*(int k) {
        Vec res(lo, hi);
        for (int i = 0; i < a.size(); i++) res.a[i] = a[i] * k;
        return res;
    }

    // Деление на число
    Vec operator/(int k) {
        if (k == 0) {
            cout << "Ошибка: деление на 0!\n";
            exit(1);
        }
        Vec res(lo, hi);
        for (int i = 0; i < a.size(); i++) res.a[i] = a[i] / k;
        return res;
    }
};

int main() {
    SetConsoleOutputCP(65001);

    // Создаём два вектора с индексами от -2 до 2
    Vec v1(-2, 2), v2(-2, 2);

    // Заполняем как в исходном примере
    for (int i = -2; i <= 2; i++) {
        v1[i] = i * 10;
        v2[i] = i + 5;
    }

    int choice, which, lo, hi, idx, k;

    while (true) {
        cout << "\n========== МЕНЮ ==========\n";
        cout << "1 - Задать новые границы векторов\n";
        cout << "2 - Заполнить вектор\n";
        cout << "3 - Вывести весь вектор\n";
        cout << "4 - Вывести один элемент по индексу\n";
        cout << "5 - Сложить v1 + v2\n";
        cout << "6 - Вычесть v1 - v2\n";
        cout << "7 - Умножить вектор на число\n";
        cout << "8 - Разделить вектор на число\n";
        cout << "0 - Выход\n";
        cout << "Выбор: ";
        cin >> choice;

        if (choice == 0) {
            cout << "Выход.\n";
            break;
        }
        else if (choice == 1) {
            cout << "Границы v1 (lo hi): ";
            cin >> lo >> hi;
            v1 = Vec(lo, hi);

            cout << "Границы v2 (lo hi): ";
            cin >> lo >> hi;
            v2 = Vec(lo, hi);
            cout << "Готово.\n";
        }
        else if (choice == 2) {
            cout << "Какой вектор заполнить (1 - v1, 2 - v2): ";
            cin >> which;

            if (which == 1) {
                cout << "Введите элементы от " << v1.lo << " до " << v1.hi << ":\n";
                for (int i = v1.lo; i <= v1.hi; i++) cin >> v1[i];
            } else {
                cout << "Введите элементы от " << v2.lo << " до " << v2.hi << ":\n";
                for (int i = v2.lo; i <= v2.hi; i++) cin >> v2[i];
            }
        }
        else if (choice == 3) {
            cout << "v1: "; v1.print();
            cout << "v2: "; v2.print();
        }
        else if (choice == 4) {
            cout << "Из какого вектора (1 - v1, 2 - v2): ";
            cin >> which;
            cout << "Индекс: ";
            cin >> idx;

            if (which == 1) cout << "v1[" << idx << "] = " << v1[idx] << "\n";
            else cout << "v2[" << idx << "] = " << v2[idx] << "\n";
        }
        else if (choice == 5) {
            cout << "v1 + v2 = ";
            (v1 + v2).print();
        }
        else if (choice == 6) {
            cout << "v1 - v2 = ";
            (v1 - v2).print();
        }
        else if (choice == 7) {
            cout << "Какой вектор умножить (1 - v1, 2 - v2): ";
            cin >> which;
            cout << "На какое число: ";
            cin >> k;

            if (which == 1) (v1 * k).print();
            else (v2 * k).print();
        }
        else if (choice == 8) {
            cout << "Какой вектор разделить (1 - v1, 2 - v2): ";
            cin >> which;
            cout << "На какое число: ";
            cin >> k;

            if (which == 1) (v1 / k).print();
            else (v2 / k).print();
        }
        else {
            cout << "Неверный пункт меню!\n";
        }
    }

    return 0;
}