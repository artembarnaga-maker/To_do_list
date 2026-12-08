#include <string>
#include <string_view>
#include <iostream>
#include <vector>
#include <Windows.h>
#include <limits>
#include <fstream>
#include <cstdlib>
#include <locale>



using namespace std;
// Путь файла куда будет сохранятся;
std::string getSavePath() {
#ifdef _WIN32
    char* appData = nullptr;
    size_t size = 0;
    // _dupenv_s возвращает 0 при успехе
    if (_dupenv_s(&appData, &size, "APPDATA") == 0 && appData != nullptr) {
        std::string path(appData);
        free(appData); // Освобождаем память!
        return path + "\\to_do_list.txt";
    }
#endif
    // Если не удалось получить путь или мы не на Windows
    return "to_do_list.txt";
}

//Сохранить результат

void saveFile(const vector<string>& tasks, const vector<bool>& isDone) {
	ofstream file("to_do_list.txt");
	if (!file) {
		cout << "Ошибка: не удалось сохранить файл!" << endl;
		return;
	}
	for (int i = 0; i < tasks.size(); i++) {
		file << (isDone[i] ? 1 : 0) << " " << tasks[i] << endl;
	}
	file.close();
}

// Проверка 
void tasksfromfile(vector<string>& tasks, vector<bool>& isDone) {
	ifstream file("to_do_list.txt");

	if (!file.is_open()) {
		return;
	}
	int status;
	string taskText;

	while (file >> status) {
		file.ignore(); // Пропускаем пробел после цифры (0 или 1)
		getline(file, taskText); // Читаем всю строку до конца

		tasks.push_back(taskText);
		isDone.push_back(status == 1); // Если 1 — true, если 0 — false
	}
}

void What_Do_You_Do(vector<string>& tasks, vector<bool>& isDone, int doin) {
	string task;
	int num;
	//1
	if (doin == 1) {
		cout << "Введите вашу потребность действий: ";
	getline(cin >> ws, task);
		tasks.push_back(task);
		isDone.push_back(false);
		

	//2
	}
	else if (doin == 2) {
		if (tasks.empty()) {
			cout << "Ошибка! Список пуст!\n";
		}
		for (int i = 0; i < tasks.size(); i++) {
			cout << i + 1 << ". " << tasks[i];
			if (isDone[i] == true) {
				cout << " [Выполнено]\n";
			}
			else {
				cout << " [Не выполнено]\n";
			}
		}
	}
	//3
	else if (doin == 3) {
		if (tasks.empty()) {
			cout << "Ошибка! Список пуст!\n";
			return;
		}
		cout << "Введите номер задачи: ";
		cin >> num;
		int index = num - 1;
		if (index >= 0 && index < tasks.size()) {
			isDone[index] = true;
		}
		else {
			cout << "Задачи с таким номером нет!\n";
			return;
		}
	}
	//4
	else if (doin == 4) {
		if (tasks.empty()) {
			cout << "Ошибка! Список пуст!\n";
			return;
		}
		cout << "Введите номер элемента для удаления: ";
		int erase;
		cin >> erase;
		int index = erase - 1;

		if (index >= 0 && index < tasks.size()) {
			tasks.erase(tasks.begin() + index);
			isDone.erase(isDone.begin() + index);
			cout << "Задача удалена\n";
		}
		else {
			cout << "Не найдено такого элемента!\n";
		}

		
	}
	//5
	else if (doin == 5) {
		if (tasks.empty()) {
			cout << "Ошибка! Список пуст!\n";
			return;
		}
		cout << "\n";
		cout << "Вы уверены что хотите очистить список? (y/n): ";
		char yes;
		cin >> yes;
		if (yes == 'y') {
			tasks.clear();
			isDone.clear();
			cout << "Очистка прошла успешно!\n";
		}
		if (yes == 'n') {
			wcout << L"Нечего не очистилось.\n";
		}
	//Проверка
		try {
			if (yes != 'y' && yes != 'n') {
				throw runtime_error("Ошибка! Неизвестное выражение попробуйте ещё раз!\n");
			}
		}
		catch (const runtime_error& e) {
			cout << e.what();
		}
	//Конец проверки
		
	}

}




int main() {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	setlocale(LC_ALL, "ru-RU");

	vector<bool> isDone;
	vector<string> tasks;
	int doin = 0;
	cout << "Если хотите выйти нажмите '6' иначе данные не сохранятся!\n";
	cout << "1. Добавить задачу. \n" << "2. Показать все задачи. \n"
	<< "3. Отметить задачу как выполненную.\n" << "4. Удалить задачу.\n" << "5. Удалить вообще все задачи.\n" << "6. Выйти и сохранить.\n";
	tasksfromfile(tasks, isDone);

	while (true) {
		cout << "\n";
		cout << "Введите команду: ";

		if (!(cin >> doin)) {
			cin.clear();
			cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
			cout << "Ошибка! Неизвестное выражение попробуйте ещё раз!\n";
			continue;
		}
		
		if (doin > 6) {
			cout << "Ошибка! Неизвестное выражение попробуйте ещё раз!\n";
			continue;
		}

		//6
		if (doin == 6) {
			
			wcout << L"\n";
			wcout << L"Вы уверены что хотите выйти? (y/n): ";
			char yes;
			cin >> yes;
			if (yes == 'y') {
				saveFile(tasks, isDone);
				cout << "Данные сохранены. Выход из программы...\n";
				break;
			}
			else {
				cout << "Ошибка! Неизвестное выражение попробуйте ещё раз!\n";
				continue;
			}
	
		}
		//6
		What_Do_You_Do(tasks, isDone, doin);
		
	}
}
