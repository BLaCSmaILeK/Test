#ifndef MATRIX_LIB_H
#define MATRIX_LIB_H

#define ROWS 4
#define COLS 11

// Функция для ввода матрицы с клавиатуры
void input_matrix(int matrix[ROWS][COLS]);

// Функция для вывода матрицы
void print_matrix(int matrix[ROWS][COLS]);

// Функция для вычисления суммы элементов в диапазоне [X, Y]
int sum_matrix_in_range(int matrix[ROWS][COLS], int X, int Y);

#endif