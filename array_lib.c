#include <stdio.h>
#include "array_lib.h"

void input_array(int array[]) {
    printf("Введите элементы массива M(%d):\n", ARRAY_SIZE);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("M[%d] = ", i);
        scanf("%d", &array[i]);
    }
}

void print_array(int array[]) {
    printf("Массив M(%d):\n", ARRAY_SIZE);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int sum_array_in_range(int array[], int X, int Y) {
    int sum = 0;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        if (array[i] >= X && array[i] <= Y) {
            sum += array[i];
        }
    }
    return sum;
}