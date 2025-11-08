#include <iostream>
#include "test.h"
#include "..\OPPO3\class.cpp" 
#include <windows.h>
int main(int argc, char** argv) {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}