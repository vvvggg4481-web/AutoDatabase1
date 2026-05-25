#include "Database.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <limits>

using namespace std;

Database::Database(const string& fname) : filename(fname) {}

// загружаем данные из csv файла
void Database::load() {
    ifstream file(filename);
    if (!file) {
        cout << "Файл не найден" << endl;
        return;
    }
    cars.clear();
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string reg, brand, man, col, dateStr;
        unsigned short year;

        // парсим строку csv (разделитель - запятая)
        getline(ss, reg, ',');
        getline(ss, brand, ',');
        getline(ss, man, ',');
        ss >> year;
        ss.ignore();
        getline(ss, dateStr, ',');
        getline(ss, col, ',');

        // дата в формате ДД.ММ.ГГГГ
        int d, m, y;
        char dot;
        stringstream ds(dateStr);
        ds >> d >> dot >> m >> dot >> y;

        cars.push_back(Car(reg, brand, man, year, Date(d, m, y), col));
    }
    file.close();
    cout << "Загружено " << cars.size() << " записей" << endl;
}

// сохраняем данные в файл
void Database::save() {
    ofstream file(filename);
    for (auto& c : cars) {
        file << c.toCSV() << endl;
    }
    file.close();
    cout << "Сохранено" << endl;
}

// выводим таблицу на экран
void Database::showAll() {
    if (cars.empty()) {
        cout << "База пуста" << endl;
        return;
    }
    cout << "\n-------------------------------------------------------------------------------" << endl;
    cout << " № | Рег.номер     | Марка         | Производитель  | Год | Дата рег.    | Цвет" << endl;
    cout << "-------------------------------------------------------------------------------" << endl;
    for (int i = 0; i < (int)cars.size(); i++) {
        cout << i + 1 << "   ";
        cars[i].print();
    }
    cout << "-------------------------------------------------------------------------------" << endl;
}

// добавляем новую машину
void Database::add() {
    string reg, brand, man, col;
    unsigned short year;
    int d, m, y;

    cin.ignore(10000, '\n');

    cout << "Рег. номер: ";
    getline(cin, reg);

    cout << "Марка: ";
    getline(cin, brand);

    cout << "Производитель: ";
    getline(cin, man);

    cout << "Год выпуска: ";
    cin >> year;

    cout << "Дата регистрации (день месяц год через пробел): ";
    cin >> d >> m >> y;

    // чистим буфер перед вводом цвета, иначе getline сработает сразу
    cin.ignore(10000, '\n');

    cout << "Цвет: ";
    getline(cin, col);
    if (col.empty()) col = "не указан";

    cars.push_back(Car(reg, brand, man, year, Date(d, m, y), col));
    cout << "Автомобиль добавлен!" << endl;
}

// удаляем по номеру строки (который видим в таблице)
void Database::remove() {
    if (cars.empty()) {
        cout << "База пуста" << endl;
        return;
    }

    int idx;
    cout << "Номер записи для удаления (1-" << cars.size() << "): ";
    cin >> idx;

    if (idx < 1 || idx >(int)cars.size()) {
        cout << "Неверный номер" << endl;
        return;
    }

    cars.erase(cars.begin() + idx - 1);
    cout << "Запись удалена" << endl;
}

// сортировка по регистрационному номеру 
void Database::sortByReg() {
    if (cars.empty()) {
        cout << "База пуста" << endl;
        return;
    }
    sort(cars.begin(), cars.end());
    cout << "Отсортировано по номеру" << endl;
}

// поиск по регистрационному номеру
void Database::searchByReg() {
    string reg;
    cin.ignore(10000, '\n');
    cout << "Введите регистрационный номер: ";
    getline(cin, reg);

    for (auto& c : cars) {
        if (c.getRegNumber() == reg) {
            cout << "Найдено:" << endl;
            c.print();
            return;
        }
    }
    cout << "Не найдено" << endl;
}

// выборка по диапазону годов 
void Database::filterByYear() {
    if (cars.empty()) {
        cout << "База пуста" << endl;
        return;
    }

    int minY, maxY;
    cout << "Диапазон годов (мин макс): ";
    cin >> minY >> maxY;

    bool found = false;
    for (auto& c : cars) {
        if (c.getYearMade() >= minY && c.getYearMade() <= maxY) {
            c.print();
            found = true;
        }
    }
    if (!found) cout << "Нет машин в этом диапазоне" << endl;
}

// ЗАДАЧА 1: кто зарегистрирован Y лет назад (рассылка)
void Database::task1_Notify(int years) {
    if (cars.empty()) {
        cout << "База пуста" << endl;
        return;
    }

    Date today(24, 5, 2026);
    bool found = false;
    cout << "\nСписок для рассылки (регистрация " << years << " лет назад):" << endl;

    for (auto& c : cars) {
        Date rd = c.getRegDate();
        int diff = today.year - rd.year;
        // проверяем, прошёл ли уже день регистрации в текущем году
        if (today.month < rd.month || (today.month == rd.month && today.day < rd.day)) {
            diff--;
        }
        if (diff == years) {
            cout << "  " << c.getRegNumber() << " (" << c.getBrand() << ")" << endl;
            found = true;
        }
    }
    if (!found) cout << "  Нет таких" << endl;
}

// ЗАДАЧА 2: перенос машин заданных марок в отдельный файл
void Database::task2_ExtractByBrands() {
    if (cars.empty()) {
        cout << "База пуста" << endl;
        return;
    }

    int mcount;
    cout << "Сколько марок ввести? ";
    cin >> mcount;
    cin.ignore(10000, '\n');

    vector<string> brands(mcount);
    for (int i = 0; i < mcount; i++) {
        cout << "Марка " << i + 1 << ": ";
        getline(cin, brands[i]);
    }

    // собираем машины нужных марок и удаляем из текущей БД
    vector<Car> extracted;
    for (auto it = cars.begin(); it != cars.end();) {
        bool match = false;
        for (string& b : brands) {
            if (it->getBrand() == b) {
                match = true;
                break;
            }
        }
        if (match) {
            extracted.push_back(*it);
            it = cars.erase(it);
        }
        else {
            ++it;
        }
    }

    if (!extracted.empty()) {
        ofstream out("extracted.txt");
        for (auto& c : extracted) {
            out << c.toCSV() << endl;
        }
        out.close();
        cout << "Перенесено " << extracted.size() << " машин в extracted.txt" << endl;
        cout << "Не забудь сохранить основную БД (пункт 5)" << endl;
    }
    else {
        cout << "Таких марок нет" << endl;
    }
}

int Database::getSize() const {
    return (int)cars.size();
}