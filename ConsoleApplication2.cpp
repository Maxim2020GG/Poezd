#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Пути к вашим файлам на диске D:
const string FILE_CITIES = "D:/cities.txt";
const string FILE_DISTANCES = "D:/distances";
const string FILE_PRICES = "D:/prices";

vector<string> readCities(const string& filename);
vector<int> readDistances(const string& filename);
vector<int> readPrices(const string& filename);
void showCities(const vector<string>& cities);
int getCityIndex(const vector<string>& cities, const string& city);
void showDistance(const vector<int>& distances, int index);
void showPrice(const vector<int>& prices, int index);

int main() {
    setlocale(LC_ALL, "Russian");
    vector<string> cities = readCities(FILE_CITIES);
    vector<int> distances = readDistances(FILE_DISTANCES);
    vector<int> prices = readPrices(FILE_PRICES);

    if (cities.size() != distances.size() || cities.size() != prices.size()) {
        cerr << "Ошибка: Несовпадение данных в файлах." << endl;
        return 1;
    }

    cout << "Список городов, куда можно поехать из Москвы:" << endl;
    showCities(cities);

    cout << "Введите номер или название города, в который хотите поехать: ";
    string cityChoice;
    getline(cin, cityChoice);

    cityChoice.erase(remove(cityChoice.begin(), cityChoice.end(), '\r'), cityChoice.end());
    cityChoice.erase(remove(cityChoice.begin(), cityChoice.end(), '\n'), cityChoice.end());

    int cityIndex = -1;
    try {
        cityIndex = stoi(cityChoice) - 1;
    }
    catch (...) {
        cityIndex = getCityIndex(cities, cityChoice);
    }

    if (cityIndex < 0 || cityIndex >= static_cast<int>(cities.size())) {
        cout << "Город не найден в списке." << endl;
        return 1;
    }

    showDistance(distances, cityIndex);
    showPrice(prices, cityIndex);

    return 0;
}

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

vector<int> readDistances(const string& filename) {
    vector<int> distances;
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Не удалось открыть файл с расстояниями: " << filename << endl;
        return distances;
    }
    string line;
    while (getline(file, line)) {
        size_t pos = line.find('.');
        if (pos != string::npos && pos + 1 < line.size()) {
            string distStr = line.substr(pos + 1);
            distStr.erase(0, distStr.find_first_not_of(" \t"));
            try {
                int dist = stoi(distStr);
                distances.push_back(dist);
            }
            catch (...) {}
        }
        else if (!line.empty()) {
            try {
                int dist = stoi(line);
                distances.push_back(dist);
            }
            catch (...) {}
        }
    }
    file.close();
    return distances;
}

vector<int> readPrices(const string& filename) {
    vector<int> prices;
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Не удалось открыть файл с ценами: " << filename << endl;
        return prices;
    }
    string line;
    while (getline(file, line)) {
        size_t pos = line.find('.');
        if (pos != string::npos && pos + 1 < line.size()) {
            string priceStr = line.substr(pos + 1);
            priceStr.erase(0, priceStr.find_first_not_of(" \t"));
            try {
                int price = stoi(priceStr);
                prices.push_back(price);
            }
            catch (...) {}
        }
        else if (!line.empty()) {
            try {
                int price = stoi(line);
                prices.push_back(price);
            }
            catch (...) {}
        }
    }
    file.close();
    return prices;
}

void showCities(const vector<string>& cities) {
    for (size_t i = 0; i < cities.size(); ++i) {
        cout << (i + 1) << ". " << cities[i] << endl;
    }
}

int getCityIndex(const vector<string>& cities, const string& city) {
    string cityLower = city;
    transform(cityLower.begin(), cityLower.end(), cityLower.begin(), ::tolower);

    for (size_t i = 0; i < cities.size(); ++i) {
        string candidate = cities[i];
        transform(candidate.begin(), candidate.end(), candidate.begin(), ::tolower);
        if (candidate == cityLower) {
            return i;
        }
    }
    return -1;
}

void showDistance(const vector<int>& distances, int index) {
    cout << "Расстояние от Москвы до выбранного города: " << distances[index] << " км." << endl;
}

void showPrice(const vector<int>& prices, int index) {
    cout << "Стоимость билета в этот город: " << prices[index] << " рублей." << endl;
}
