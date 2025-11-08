#include "class.h"
#include <windows.h>


int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    vector<StudentWork> works = readFile("student_works.txt");

    // Ввод данных пользователем
    char choice;
    do {
        cout << "\nХотите добавить новую работу? (y/n): ";
        std::cin >> choice;
        std::cin.ignore();

        if (choice == 'y' || choice == 'Y') {
            addStudentWork(works);
        }
    } while (choice == 'y' || choice == 'Y');

    printAllWorks(works);

    sort(works.begin(), works.end(), sortirovkaName);

    cout << "\nВсе работы (отсортированы по фамилии):" << endl;
    for (const auto& work : works) {
        cout << work << endl;
    }

    string start, end;
    cout << "\nВведите две даты для фильтрации (формат: ГГГГ.ММ.ДД): ";
    std::cin >> start >> end;

    cout << "\nРаботы в интервале " << start << " - " << end << ":" << endl;
    bool found = false;
    for (const auto& work : works) {
        if (checkDate(work, start, end)) {
            cout << work << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "В указанном интервале работ не найдено." << endl;
    }

    return 0;
}