#include <iostream>
#include <windows.h>
#include "Database.h"
using namespace std;
int main() {
	// Включаем поддержку русского языка в консоли
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
	Database db("cars.csv");
	int choice;
	do {
		cout << "\n=== БАЗА ДАННЫХ АВТОМОБИЛИ ===\n";
		cout << "1. Загрузить из файла\n";
		cout << "2. Показать все автомобили\n";
		cout << "3. Добавить автомобиль\n";
		cout << "4. Удалить автомобиль\n";
		cout << "5. Сохранить в файл\n";
		cout << "6. Сортировка по рег. номеру\n";
		cout << "7. Поиск по рег. номеру\n";
		cout << "8. Выборка по году выпуска\n";
		cout << "9. Задача 1: оповестить владельцев (Y лет назад)\n";
		cout << "10. Задача 2: перенести авто по маркам\n";
		cout << "0. Выход\n";
		cout << "-> ";
		cin >> choice;
		if (choice == 1) db.load();
		else if (choice == 2) db.showAll();
		else if (choice == 3) db.add();
		else if (choice == 4) db.remove();
		else if (choice == 5) db.save();
		else if (choice == 6) db.sortByReg();
		else if (choice == 7) db.searchByReg();
		else if (choice == 8) db.filterByYear();
		else if (choice == 9) {
			int y;
			cout << "Лет назад: ";
			cin >> y;
			db.task1_Notify(y);
		}
		else if (choice == 10) db.task2_ExtractByBrands();
		else if (choice != 0) cout << "Неверный выбор" << endl;
	} while (choice != 0);
	return 0;
}