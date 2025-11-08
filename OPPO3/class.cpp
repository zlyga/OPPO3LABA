#include "class.h"
#include <fstream>    
#include <regex>
#include <algorithm>
#include <sstream>
#include <iomanip>
#include <chrono>

using std::ifstream;
using std::cerr;
using std::endl;
using std::cin;
using std::sort;
using std::regex;
using std::smatch;
using std::regex_search;
using std::istringstream;
using std::get_time;
using std::getline;

StudentWork::StudentWork(const string& name, const string& topic, const std::tm& date)
    : studentName(name), topicName(topic), date(date) {
}

// Функция для преобразования строки в tm
std::tm parseDate(const string& s) {
    std::tm date = {};
    istringstream ss(s);
    ss >> get_time(&date, "%Y.%m.%d");
    return date;
}

// Функция для форматирования tm даты в строку
string formatDate(const std::tm& date) {
    std::ostringstream ss;
    ss << std::put_time(&date, "%Y.%m.%d");
    return ss.str();
}

ostream& operator<<(ostream& os, const StudentWork& item) {
    os << item.studentName << " \"" << item.topicName << "\" " << formatDate(item.date);
    return os;
}

string getlastName(const StudentWork& work) {
    string name = work.getName();
    size_t pos = name.find(' ');
    if (pos != string::npos) {
        return name.substr(0, pos);
    }
    return name;
}

bool sortirovkaName(const StudentWork& a, const StudentWork& b) {
    return getlastName(a) < getlastName(b);
}

// Исправленная функция проверки даты с использованием time_t
bool checkDate(const StudentWork& work, const string& start, const string& end) {
    std::tm date = work.getDate();
    std::tm startDate = parseDate(start);
    std::tm endDate = parseDate(end);

    // Преобразуем даты в time_t для корректного сравнения
    std::time_t dateTime = std::mktime(&date);
    std::time_t startTime = std::mktime(&startDate);
    std::time_t endTime = std::mktime(&endDate);

    if (startTime <= endTime) {
        return (dateTime >= startTime && dateTime <= endTime);
    }
    else {
        return (dateTime >= endTime && dateTime <= startTime);
    }
}

vector<StudentWork> readFile(const string& filename) {
    vector<StudentWork> works;
    ifstream file(filename);

    if (!file.is_open()) {
        cerr << "Ошибка открытия файла: " << filename << endl;
        return works;
    }

    regex datePattern(R"(\b\d{4}\.\d{2}\.\d{2}\b)");
    regex topicPattern(R"(\"([^\"]+)\")");
    regex namePattern(R"(^[^\"]+?(?=\s*\")|^[^\"]+$)");

    string line;
    while (getline(file, line)) {
        smatch dateMatches, topicMatches, nameMatches;
        string date, topic, name;

        if (line.empty()) {
            continue;
        }

        if (regex_search(line, dateMatches, datePattern)) {
            date = dateMatches[0];
        }

        if (regex_search(line, topicMatches, topicPattern)) {
            topic = topicMatches[1];
        }

        if (regex_search(line, nameMatches, namePattern)) {
            name = nameMatches[0];
            // Убираем лишние пробелы в конце имени
            while (!name.empty() && name.back() == ' ') {
                name.pop_back();
            }
        }

        if (!name.empty() && !topic.empty() && !date.empty()) {
            works.emplace_back(name, topic, parseDate(date));
        }
    }

    file.close();
    return works;
}

// Функция для ввода данных пользователем
void addStudentWork(vector<StudentWork>& works) {
    string name, topic, date;

    cout << "\n Добавление новой работы " << endl;

    cout << "Введите ФИО студента: ";
    getline(cin, name);

    cout << "Введите название темы: ";
    getline(cin, topic);

    cout << "Введите дату выдачи (формат: ГГГГ.ММ.ДД): ";
    getline(cin, date);

    regex datePattern(R"(\b\d{4}\.\d{2}\.\d{2}\b)");
    if (!regex_match(date, datePattern)) {
        cout << "Ошибка: неверный формат даты! Используйте ГГГГ.ММ.ДД" << endl;
        return;
    }

    // Добавляем новую работу с преобразованной датой
    works.emplace_back(name, topic, parseDate(date));
    cout << "Работа успешно добавлена!" << endl;
}

// Функция для вывода всех работ
void printAllWorks(const vector<StudentWork>& works) {
    cout << "\nВсе работы " << endl;
    if (works.empty()) {
        cout << "Работ нет." << endl;
        return;
    }

    for (size_t i = 0; i < works.size(); ++i) {
        cout << (i + 1) << ". " << works[i] << endl;
    }
    cout << "Всего работ: " << works.size() << endl;
}