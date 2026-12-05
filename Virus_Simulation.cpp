#include <iostream>
#include <random>
#include <cmath>
#include <fstream>
#include <thread>
#include <chrono>


using namespace std;

int RandomPoint(int min, int max) {
	int result;
	random_device rd;
	mt19937 gen(rd());
	uniform_int_distribution<> dist(min, max);

	result = dist(gen);
	return result;
}

int countInfected = 0;
int countSaved = 0;
int countDays = 0;
int countInfectedCities = 0;
int countCities = 0;
int countHumans = 0;



template <typename T>
class Map {
	T** map;
	int size;
public:
	Map(int size) : size(size), map(nullptr) {
		map = new T * [size];
		for (int i = 0; i < size; i++) {
			map[i] = new char[size];
		}
	}

	~Map() {
		for (int i = 0; i < size; i++) {
			delete map[i];
		}
		delete[] map;
		map = nullptr;
	}

	void SetMapBorders() {
		for (int i = 0; i < size; i++) {
			for (int j = 0; j < size; j++) {
				if (i == 0 || j == 0 || i == size - 1 || j == size - 1)
				{
					map[i][j] = '=';
				}
				else { map[i][j] = '.'; }
			}
		}
	}

	void SetCities() {
		int x, y, count = 0;

		for (int i = 0; i < size; i++) {
			for (int j = 0; j < size; j++) {
				x = RandomPoint(1, size - 2);
				y = RandomPoint(1, size - 2);
				if (map[x - 1][y - 1] != '0' && map[x - 1][y] != '0' && map[x - 1][y + 1] != '0'
					&& map[x][y - 1] != '0' && map[x][y + 1] != '0' && map[x + 1][y - 1] != '0' && map[x + 1][y] != 0 && map[x + 1][y + 1] != '0')
				{
					map[x][y] = '0';
					count++;

					if (count > (size * size) / 20) break;
				}
			}
		}
		for (int i = 0; i < size; i++) {
			for (int j = 0; j < size; j++) {
				if (map[i][j] == '0') { countCities++; }
			}
		}
	}

	void SetVirus() {
		int x, y;
		x = RandomPoint(1, size - 2);
		y = RandomPoint(1, size - 2);
		bool SetVirus = false;

		while (!SetVirus) {
			for (int i = 0; i < size; i++) {
				for (int j = 0; j < size; j++) {
					if (map[x - 1][y - 1] != '0' || map[x - 1][y - 1] != '8'
						&& map[x - 1][y] != '0' || map[x - 1][y] != '8'
						&& map[x - 1][y + 1] != '0' || map[x - 1][y + 1] != '8'
						&& map[x][y - 1] != '0' || map[x][y - 1] != '8'
						&& map[x][y + 1] != '0' || map[x][y + 1] != '8'
						&& map[x + 1][y - 1] != '0' || map[x + 1][y - 1] != '8'
						&& map[x + 1][y] != '0' || map[x + 1][y] != '8'
						&& map[x + 1][y + 1] != '0' || map[x + 1][y + 1] != '8')
					{
						map[x][y] = 'V';
						SetVirus = true;

					}
				}
			}

		}
	}

	void SetHumans() {
		int x, y, count = 0;;

		for (int i = 0; i < size; i++) {
			for (int j = 0; j < size; j++) {
				x = RandomPoint(1, size - 2);
				y = RandomPoint(1, size - 2);
				if (map[x][y] != '0')
				{
					map[x][y] = '8';
					count++;
					if (count > (size * size) / 6) break;
				}
			}
		}
		for (int i = 0; i < size; i++) {
			for (int j = 0; j < size; j++) {
				if (map[i][j] == '8') { countHumans++; }
			}
		}

	}

	void Move() {
		countDays++;
		PrintMatrix();
		this_thread::sleep_for(chrono::milliseconds(600));
		system("cls");
		for (int i = 1; i < size - 1; i++) {
			for (int j = 1; j < size - 1; j++) {

				if (map[i][j] == 'V') {
					if (map[i - 1][j] == '.') {
						map[i - 1][j] = 'V';
					}
					else if (map[i - 1][j] == '8') {
						map[i - 1][j] = 'X';
						countInfected++;
					}

					if (map[i][j + 1] == '.') {
						map[i][j + 1] = 'V';
					}
					else if (map[i][j + 1] == '8') {
						map[i][j + 1] = 'X';
						countInfected++;
					}

					if (map[i + 1][j] == '.') {
						map[i + 1][j] = 'V';
					}
					else if (map[i + 1][j] == '8') {
						map[i + 1][j] = 'X';
						countInfected++;
					}

					if (map[i][j - 1] == '.') {
						map[i][j - 1] = 'V';
					}
					else if (map[i][j - 1] == '8') {
						map[i][j - 1] = 'X';
						countInfected++;
					}
				}

				if (map[1][j] == '8') { map[1][j] = '.'; countSaved++; }
				if (map[i][1] == '8') { map[i][1] = '.'; countSaved++; }
				if (map[size - 2][j] == '8') { map[size - 2][j] = '.'; countSaved++; }
				if (map[i][size - 2] == '8') { map[i][size - 2] = '.'; countSaved++; }


				if (map[i][j] == '8' && map[i - 1][j] == '0' && i <= size / 2) {
					map[i][j] = '8';
				}
				else if (map[i][j] == '8' && map[i - 1][j] == '.' && i <= size / 2)
				{
					map[i][j] = '.';
					map[i - 1][j] = '8';
				}

				if (map[i][j] == 'X' && map[i - 1][j] == '0' && i <= size / 2) {
					map[i - 1][j] = 'X';
					countInfectedCities++;

				}
				else if (map[i][j] == 'X' && map[i - 1][j] == '.' && i <= size / 2)
				{
					map[i][j] = '.';
					map[i - 1][j] = 'X';
				}

				if (map[i][j] == 'X' && map[i - 1][j] == '8' && i <= size / 2) {
					map[i - 1][j] = 'X';
					countInfected++;
				}
			}
		}


		/////////////////////
		for (int i = size - 3; i > size / 2; i--) {
			for (int j = 1; j < size - 1; j++) {

				if (map[i][j] == '8' && map[i + 1][j] == '0') {
					map[i][j] = '8';
				}
				else if (map[i][j] == '8' && map[i + 1][j] == '.')
				{
					map[i][j] = '.';
					map[i + 1][j] = '8';
				}

				if (map[i][j] == 'X' && map[i + 1][j] == '0') {
					map[i + 1][j] = 'X';
					countInfectedCities++;

				}
				else if (map[i][j] == 'X' && map[i + 1][j] == '.')
				{
					map[i][j] = '.';
					map[i + 1][j] = 'X';
				}

				if (map[i][j] == 'X' && map[i + 1][j] == '8') {
					map[i + 1][j] == 'X';
					countInfected++;
				}
			}

		}

		PrintMatrix();
		this_thread::sleep_for(chrono::milliseconds(600));
		system("cls");



	}

	void PrintVoidMatrix() {
		for (int i = 0; i < size; i++) {
			for (int j = 0; j < size; j++) {
				cout << " ";
			}
			cout << endl;
		}
	}

	void Simulation() {
		bool havePoints = false;

		while (!havePoints) {
			for (int i = 1; i < size - 1; i++) {
				for (int j = 1; j < size - 1; j++) {
					if (map[i][j] == '.' || map[i][j] == '8')
					{
						Move();

						havePoints = true;
					}

				}
			}
		}
		//---------------------------
		for (int i = 1; i < size - 1;i++) {
			for (int j = 1; j < size - 1; j++) {
				if (map[i][j] == '.') {
					map[i][j] = 'V';
					countDays++;
				}
			}
		}
	}

	void SaveToFile() {
		int simulationNumber = 1;
		ifstream counterIn("SimulationCounter.txt");
		if (counterIn) {
			counterIn >> simulationNumber;
			simulationNumber++;
		}
		counterIn.close();

		ofstream counterOut("SimulationCounter.txt");
		if (counterOut) {
			counterOut << simulationNumber;
		}
		counterOut.close();

		int countSavedCities = countCities - countInfectedCities;
		ofstream out("Simulations.txt", ios::app);
		if (!out) {
			cout << "Write error!" << endl;
		}

		out << "Simulation: " << simulationNumber << ". " << endl;
		out << "Count of infected people:	  " << countInfected << endl;
		out << "Count of saved people:		  " << countSaved << endl;
		out << "Days from the start of infection: " << countDays << endl;
		out << "Count of infected cities:	  " << countInfectedCities << endl;
		out << "Count of saved cities:		  " << countSavedCities << endl;
		out << "" << endl;
		cout << " Статистические данные симуляции сохранены!" << endl;

		out.close();
	}

	void PrintMatrix() {
		for (int i = 0; i < size; i++) {
			for (int j = 0; j < size; j++) {
				cout << map[i][j] << " ";
			}
			cout << endl;
		}
	}


};


int main() {
	setlocale(LC_ALL, "RU");
	int size;
	bool invalidValue = false;
	cout << "\t\t\tДобро пожаловать в симуляцию заражения!" << endl;
	cout << "После введения размера симуляция начнётся автоматически и завершится после заражения всей карты. \n";
	cout << "Статистические данные сохраняются в файл, вы сможете просмотреть их после окончания симуляции." << endl;
	cout << "ВНИМАНИЕ! Данная программа не предназначена для симуляции внеземных или неизвестных науке вирусов!" << endl;
	cout << endl << endl << endl;
	cout << "Введите размер карты для симуляции (оптимальный размер карты от 15 до 25 точек): " << endl;
	while (!invalidValue) {
		cin >> size;
		try
		{
			if (size < 10)
				throw invalid_argument("Размер слишком маленький");
			invalidValue = true;
		}
		catch (invalid_argument& e) {
			cout << "Ошибка: " << e.what() << endl;
		}
	}
	system("cls");

	Map<char> map(size);
	map.SetMapBorders();
	map.SetCities();
	map.SetHumans();
	map.SetVirus();
	map.Simulation();
	map.PrintMatrix();

	cout << endl << endl;
	cout << "Дней с момента заражения: " << countDays << ". " << endl;
	cout << endl;
	map.SaveToFile();



}
