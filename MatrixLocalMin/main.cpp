#include <iostream>
#include <ctime>
#include "..\Algorithms\algorithm.h"
#include <windows.h>

#define MAX_N 100

//--------------------------------------------------
void printRed(const std::string& text) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_INTENSITY);
    std::cout << text;
    SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
}

void printGreen(const std::string& text) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    std::cout << text;
    SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
}
//-------------------------------------------------
bool checkLocalMin(int matrix[][MAX_N], int n, int value, int row, int col) {
    if (row > 0 && matrix[row - 1][col] <= value) return false;
    if (row < n - 1 && matrix[row + 1][col] <= value) return false;
    if (col > 0 && matrix[row][col - 1] <= value) return false;
    if (col < n - 1 && matrix[row][col + 1] <= value) return false;
    return true;
}

void runTest(int testNumber, int n, int matrix[][MAX_N], int expected1, int expected2 = -1, int repeat = 50) {
    bool failed = false;

    for (int t = 0; t < repeat; t++) { // на случай если не увидел где-то локальный минимум
        int result = findLocalMin(matrix, n);

        // координаты result
        int found_i = -1, found_j = -1;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (matrix[i][j] == result) {
                    found_i = i;
                    found_j = j;
                }

        if (!checkLocalMin(matrix, n, result, found_i, found_j)) {
            failed = true;
            break;
        }

        if (result != expected1 && result != expected2 && expected2 != -1) {
            failed = true;
            break;
        }

        if (result != expected1 && expected2 == -1) { // только один вариант
            failed = true;
            break;
        }
    }

    std::cout << testNumber << ". ";
    if (failed)
        printRed("FAILED\n");
    else
        printGreen("PASSED\n");
}


//-----------------------------------
void testBasicMatrix() {
    const int n = 3;
    int matrix[MAX_N][MAX_N] = {
        {3, 1, 2},
        {5, 8, 4},
        {7, 6, 9}
    };
    runTest(1, n, matrix, 1, 6);
}

void testSingleElement() {
    const int n = 1;
    int matrix[MAX_N][MAX_N] = { {42} };
    runTest(2, n, matrix, 42);
}

void testTwoByTwo() {
    const int n = 2;
    int matrix[MAX_N][MAX_N] = {
        {5, 2},
        {7, 3}
    };
    runTest(3, n, matrix, 2, 3);
}

void testCornerMin() {
    const int n = 3;
    int matrix[MAX_N][MAX_N] = {
        {6, 5, 1},
        {7, 8, 9},
        {10,11,12}
    };
    runTest(4, n, matrix, 1);
}

void testMiddleMin() {
    const int n = 3;
    int matrix[MAX_N][MAX_N] = {
        {8,7,6}, 
        {5,1,4},
        {9,3,10}
    };
    runTest(5, n, matrix, 1);
}

void testSidesMin() {
    const int n = 3;
    int matrix[MAX_N][MAX_N] = {
        {9,8,7},
        {6,5,1},
        {3,2,4}
    };
    runTest(6, n, matrix, 1, 2);
}

//-----------------------------------
int main() {
    srand(time(0));

    testBasicMatrix();
    testSingleElement();
    testTwoByTwo();
    testCornerMin();
    testMiddleMin();
    testSidesMin();

    return 0;
}
