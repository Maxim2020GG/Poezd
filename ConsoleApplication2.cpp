#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

vector<string> readCities(const string& filename) {
    vector<string> cities;
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Не удалось открыть файл с городами: " << filename << endl;
        return cities;
    }
    string line;
    while (getline(file, line)) {
        size_t pos = line.find('.');
        if (pos != string::npos && pos + 1 < line.size()) {
            string city = line.substr(pos + 1);
            city.erase(0, city.find_first_not_of(" \t"));
            if (!city.empty()) {
                cities.push_back(city);
            }
        }
        else if (!line.empty()) {
            cities.push_back(line);
        }
    }
    file.close();
    return cities;
}

vector<int> readNumbers(const string& filename) {
    vector<int> numbers;
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Не удалось открыть файл: " << filename << endl;
        return numbers;
    }
    string line;
    while (getline(file, line)) {
        size_t pos = line.find('.');
        string numberStr;
        if (pos != string::npos && pos + 1 < line.size()) {
            numberStr = line.substr(pos + 1);
            numberStr.erase(0, numberStr.find_first_not_of(" \t"));
        }
        else {
            numberStr = line;
        }
        try {
            int number = stoi(numberStr);
            numbers.push_back(number);
        }
        catch (...) {
            // пропускаем некорректные строки
        }
    }
    file.close();
    return numbers;
}

void printVector(const string& header, const vector<string>& vec) {
    cout << header << endl;
    for (size_t i = 0; i < vec.size(); ++i) {
        cout << i + 1 << ". " << vec[i] << endl;
    }
    cout << endl;
}

void printVector(const string& header, const vector<int>& vec) {
    cout << header << endl;
    for (size_t i = 0; i < vec.size(); ++i) {
        cout << i + 1 << ". " << vec[i] << endl;
    }
    cout << endl;
}

int findCityIndex(const vector<string>& cities, const string& city) {
    string cityLower = city;
    transform(cityLower.begin(), cityLower.end(), cityLower.begin(), ::tolower);
    for (size_t i = 0; i < cities.size(); ++i) {
        string candidate = cities[i];
        transform(candidate.begin(), candidate.end(), candidate.begin(), ::tolower);
        if (candidate == cityLower) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int main() {
    setlocale(LC_ALL, "Russian");

    const string FILE_CITIES = "D:/РЖД/ConsoleApplication1/cities.txt";
    const string FILE_DISTANCES = "D:/РЖД/ConsoleApplication1/distances.txt";
    const string FILE_PRICES = "D:/РЖД/ConsoleApplication1/prices.txt";

    auto cities = readCities(FILE_CITIES);
    auto distances = readNumbers(FILE_DISTANCES);
    auto prices = readNumbers(FILE_PRICES);

    if (cities.empty() || distances.empty() || prices.empty()) {
        cerr << "Ошибка: один или несколько файлов пусты или отсутствуют." << endl;
        return 1;
    }

    if (cities.size() != distances.size() || cities.size() != prices.size()) {
        cerr << "Ошибка: несоответствие количества данных в файлах." << endl;
        return 1;
    }

    // Вывести содержимое файлов
    printVector("Список городов:", cities);
    printVector("Расстояния (в км):", distances);
    printVector("Цены (в рублях):", prices);

    cout << "Введите номер или название города, в который хотите поехать: ";
    string input;
    getline(cin, input);

    input.erase(remove(input.begin(), input.end(), '\r'), input.end());
    input.erase(remove(input.begin(), input.end(), '\n'), input.end());
    int cityIndex = -1;
    try {
        cityIndex = stoi(input) - 1;
    }
    catch (...) {
        cityIndex = findCityIndex(cities, input);
    }

    if (cityIndex < 0 || cityIndex >= static_cast<int>(cities.size())) {
        cout << "Город не найден в списке." << endl;
        return 1;
    }

    cout << "\nВаш маршрут: Москва -> " << cities[cityIndex] << endl;
    cout << "Расстояние: " << distances[cityIndex] << " км." << endl;
    cout << "Стоимость билета: " << prices[cityIndex] << " рублей." << endl;

    return 0;
}
