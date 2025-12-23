#ifndef ARRAY_LIB_H
#define ARRAY_LIB_H

#define ARRAY_SIZE 11

// Функция для ввода массива с клавиатуры  
void input_array(int array[]);

// Функция для вывода массива
void print_array(int array[]);

// Функция для вычисления суммы элементов в диапазоне [X, Y]
int sum_array_in_range(int array[], int X, int Y);

#endif