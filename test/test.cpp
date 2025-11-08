#include "test.h"
#include "..\OPPO3\class.h"
#include <windows.h>

class RussianConsoleSetup {
public:
    RussianConsoleSetup() {
        SetConsoleOutputCP(1251);
        SetConsoleCP(1251);
    }
};

RussianConsoleSetup consoleSetup;

TEST(StudentWorkTests, ParseDateTest) {
    std::tm date1 = parseDate("2023.05.15");
    EXPECT_EQ(date1.tm_year + 1900, 2023);
    EXPECT_EQ(date1.tm_mon + 1, 5);
    EXPECT_EQ(date1.tm_mday, 15);

    std::tm date2 = parseDate("2024.12.01");
    EXPECT_EQ(date2.tm_year + 1900, 2024);
    EXPECT_EQ(date2.tm_mon + 1, 12);
    EXPECT_EQ(date2.tm_mday, 1);
}

TEST(StudentWorkTests, GetLastNameTest) {
    StudentWork work1("Иванов Иван", "Тема1", parseDate("2023.05.15"));
    EXPECT_EQ(getlastName(work1), "Иванов");

    StudentWork work2("Петров", "Тема2", parseDate("2023.06.01"));
    EXPECT_EQ(getlastName(work2), "Петров");

    StudentWork work3("Сидорова Анна Мария", "Тема3", parseDate("2023.07.01"));
    EXPECT_EQ(getlastName(work3), "Сидорова");
}

TEST(StudentWorkTests, CheckDateTest) {
    StudentWork work("Иванов Иван", "Тема", parseDate("2023.06.01"));

    EXPECT_TRUE(checkDate(work, "2023.05.01", "2023.07.01"));
    EXPECT_FALSE(checkDate(work, "2023.07.01", "2023.08.01"));
    EXPECT_TRUE(checkDate(work, "2023.07.01", "2023.05.01"));
}

TEST(StudentWorkTests, SortByNameTest) {
    vector<StudentWork> works = {
        StudentWork("Петров Алексей", "Тема1", parseDate("2023.01.01")),
        StudentWork("Иванов Иван", "Тема2", parseDate("2023.01.02")),
        StudentWork("Абрамов Петр", "Тема3", parseDate("2023.01.03"))
    };

    sort(works.begin(), works.end(), sortirovkaName);

    EXPECT_EQ(getlastName(works[0]), "Абрамов");
    EXPECT_EQ(getlastName(works[1]), "Иванов");
    EXPECT_EQ(getlastName(works[2]), "Петров");
}

TEST(StudentWorkTests, OutputOperatorTest) {
    StudentWork work("Иванов Иван", "Тема тест", parseDate("2023.05.15"));
    std::stringstream ss;
    ss << work;

    EXPECT_EQ(ss.str(), "Иванов Иван \"Тема тест\" 2023.05.15");
}

TEST(StudentWorkTests, ReadFileCountTest) {
    vector<StudentWork> works = readFile("test_data.txt");
    EXPECT_EQ(works.size(), 5);
}

TEST(StudentWorkTests, ReadFileContentTest) {
    vector<StudentWork> works = readFile("test_data.txt");

    // Проверяем что записи прочитались корректно
    bool foundAny = false;
    for (const auto& work : works) {
        string lastName = getlastName(work);
        if (!lastName.empty()) {
            foundAny = true;
            break;
        }
    }

    EXPECT_TRUE(foundAny);
}