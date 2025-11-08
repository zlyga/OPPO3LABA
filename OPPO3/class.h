#pragma once
#pragma once
#include <iostream>   
#include <string>     
#include <vector>     
#include <ctime>
#include <algorithm>

using std::cout;
using std::string;
using std::ostream;
using std::vector;
using std::endl;

class StudentWork {
private:
    string studentName;  // Имя студента
    string topicName;    // Название темы
    std::tm date;        // Дата выдачи

public:
    StudentWork(const string& name, const string& topic, const std::tm& date);

    friend ostream& operator<<(ostream& os, const StudentWork& dt);
    string getName() const { return studentName; }
    string getTopic() const { return topicName; }
    std::tm getDate() const { return date; }
};

// Вспомогательные функции для работы с датами
std::tm parseDate(const string& s);
string formatDate(const std::tm& date);
string getlastName(const StudentWork& work);
bool sortirovkaName(const StudentWork& a, const StudentWork& b);
bool checkDate(const StudentWork& work, const string& start, const string& end);

// Функции для работы с файлами и данными
vector<StudentWork> readFile(const string& filename);
void addStudentWork(vector<StudentWork>& works);
void printAllWorks(const vector<StudentWork>& works);