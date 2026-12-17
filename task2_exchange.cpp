#include <windows.h>
#include <iostream>
#include <list>
#include <string>

using namespace std;

// Сведения о квартире
struct Flat {
    int rooms;        // количество комнат
    double area;      // площадь
    int floor;        // этаж
    string district;  // район
};

// Заявка на обмен
struct Request {
    Flat have; // что отдаём
    Flat want; // что ищем
};

// Проверка: комнаты и этаж совпадают, площадь отличается не более чем на 10%
bool match(Flat a, Flat b) {
    if (a.rooms != b.rooms) return false;
    if (a.floor != b.floor) return false;

    double maxArea = a.area;
    if (b.area > maxArea) maxArea = b.area;

    double diff = a.area - b.area;
    if (diff < 0) diff = -diff; // модуль разницы

    if (diff <= maxArea * 0.1) return true;
    else return false;
}

// Вывод одной квартиры
void printFlat(Flat f) {
    cout << f.rooms << "-комн, " << f.area << "м2, этаж " << f.floor << ", район " << f.district;
}

// Ввод одной квартиры с клавиатуры
Flat inputFlat() {
    Flat f;
    cout << "  Количество комнат: ";
    cin >> f.rooms;
    cout << "  Площадь: ";
    cin >> f.area;
    cout << "  Этаж: ";
    cin >> f.floor;
    cout << "  Район: ";
    cin >> f.district;
    return f;
}

// Ввод заявки с клавиатуры
Request inputRequest() {
    Request r;
    cout << "Что отдаёте (имеющаяся квартира):\n";
    r.have = inputFlat();
    cout << "Что хотите получить (искомая квартира):\n";
    r.want = inputFlat();
    return r;
}

int main() {
    SetConsoleOutputCP(65001);

    list<Request> kart; // Картотека заявок

    int choice;

    while (true) {
        cout << "\n========== МЕНЮ ==========\n";
        cout << "1 - Ввод новой заявки (просто добавить в картотеку)\n";
        cout << "2 - Поиск варианта обмена для новой заявки\n";
        cout << "3 - Вывод всей картотеки\n";
        cout << "0 - Выход\n";
        cout << "Выбор: ";
        cin >> choice;

        if (choice == 0) {
            cout << "Выход из программы.\n";
            break;
        }
        else if (choice == 1) {
            // Просто вводим заявку и кладём в конец списка
            Request r = inputRequest();
            kart.push_back(r);
            cout << "Заявка добавлена в картотеку.\n";
        }
        else if (choice == 2) {
            // Вводим заявку и ищем для неё пару
            Request r = inputRequest();

            bool found = false;
            list<Request>::iterator it = kart.begin();

            while (it != kart.end()) {
                // Проверяем, подходят ли квартиры друг другу с обеих сторон
                if (match(r.want, it->have) && match(r.have, it->want)) {
                    cout << "\nНайден подходящий вариант обмена!\n";
                    cout << "Карточка из картотеки: ";
                    printFlat(it->have);
                    cout << " <-> ";
                    printFlat(it->want);
                    cout << "\n";

                    it = kart.erase(it); // удаляем карточку из списка
                    found = true;
                    break;
                }
                else {
                    ++it;
                }
            }

            if (!found) {
                cout << "\nПодходящего варианта нет. Добавляем заявку в картотеку.\n";
                kart.push_back(r);
            }
        }
        else if (choice == 3) {
            cout << "\n=== Вся картотека ===\n";
            if (kart.empty()) {
                cout << "Картотека пуста.\n";
            }
            else {
                int num = 1;
                list<Request>::iterator it = kart.begin();
                while (it != kart.end()) {
                    cout << num << ". ";
                    printFlat(it->have);
                    cout << " <-> ";
                    printFlat(it->want);
                    cout << "\n";
                    num++;
                    ++it;
                }
            }
        }
        else {
            cout << "Неверный пункт меню!\n";
        }
    }

    return 0;
}