#include <cstdlib>
#include <ctime>
#include "algorithm.h"
int findLocalMin(int matrix[][MAX_N], int n) {
    //random pos
    int i = rand() % n;
    int j = rand() % n;
    while (true) {
        int current = matrix[i][j];
        int next_i = i;
        int next_j = j;
        //top
        if (i > 0 && matrix[i-1][j] < matrix[next_i][next_j]) {
            next_i = i - 1; next_j = j;
        }
        //bot
        if (i < n - 1 && matrix[i + 1][j] < matrix[next_i][next_j]) {
            next_i = i + 1; next_j = j;
        }
        //left
        if (j > 0 && matrix[i][j-1] < matrix[next_i][next_j]) {
            next_i = i; next_j = j-1;
        }
        //right
        if (j < n - 1 && matrix[i][j + 1] < matrix[next_i][next_j]) {
            next_i = i; next_j = j + 1;
        }
        if (next_i == i && next_j == j) {
            return matrix[i][j];
        }
        i = next_i;
        j = next_j;
    }
}