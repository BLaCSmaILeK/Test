#include <stdio.h>
#include "matrix_lib.h"

void input_matrix(int matrix[ROWS][COLS]) {
    printf("Введите элементы матрицы %dx%d:\n", ROWS, COLS);
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("S[%d][%d] = ", i, j);
            scanf("%d", &matrix[i][j]);
        }
    }
}

void print_matrix(int matrix[ROWS][COLS]) {
    printf("Матрица %dx%d:\n", ROWS, COLS);
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d\t", matrix[i][j]);
        }
        printf("\n");
    }
}

int sum_matrix_in_range(int matrix[ROWS][COLS], int X, int Y) {
    int sum = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (matrix[i][j] >= X && matrix[i][j] <= Y) {
                sum += matrix[i][j];
            }
        }
    }
    return sum;
}