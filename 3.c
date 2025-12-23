#include <stdio.h>
#include <locale.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#define LIB_HANDLE HMODULE
#define LOAD_LIBRARY(lib) LoadLibraryA(lib)
#define GET_FUNCTION(handle, func) GetProcAddress(handle, func)
#define CLOSE_LIBRARY(handle) FreeLibrary(handle)
#else
#include <dlfcn.h>
#define LIB_HANDLE void*
#define LOAD_LIBRARY(lib) dlopen(lib, RTLD_LAZY)
#define GET_FUNCTION(handle, func) dlsym(handle, func)
#define CLOSE_LIBRARY(handle) dlclose(handle)
#endif

void display_menu() {
    printf("\n=== МЕНЮ ===\n");
    printf("1. Работа с массивом M(11)\n");
    printf("2. Работа с матрицей S(4x11)\n");
    printf("3. Выход\n");
    printf("Выберите опцию: ");
}

int get_choice() {
    int choice;
    scanf("%d", &choice);
    return choice;
}

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");
    int choice;
    LIB_HANDLE lib_handle = NULL;

    do {
        display_menu();
        choice = get_choice();

        if (choice == 3) {
            printf("Выход из программы.\n");
            break;
        }

        // Закрываем предыдущую библиотеку, если была загружена
        if (lib_handle != NULL) {
            CLOSE_LIBRARY(lib_handle);
            lib_handle = NULL;
        }

        // Загружаем соответствующую библиотеку
        if (choice == 1) {
#ifdef _WIN32
            lib_handle = LOAD_LIBRARY("array_lib.dll");
#else
            lib_handle = LOAD_LIBRARY("./libarray.so");
#endif
        }
        else if (choice == 2) {
#ifdef _WIN32
            lib_handle = LOAD_LIBRARY("matrix_lib.dll");
#else
            lib_handle = LOAD_LIBRARY("./libmatrix.so");
#endif
        }
        else {
            printf("Неверный выбор! Попробуйте снова.\n");
            continue;
        }

        if (lib_handle == NULL) {
#ifdef _WIN32
            printf("Ошибка загрузки библиотеки: %d\n", GetLastError());
#else
            printf("Ошибка загрузки библиотеки: %s\n", dlerror());
#endif
            continue;
        }

        // Получаем указатели на функции
        void (*input_func)(void*) = NULL;
        void (*print_func)(void*) = NULL;
        int (*sum_func)(void*, int, int) = NULL;

        if (choice == 1) {
            input_func = (void(*)(void*))GET_FUNCTION(lib_handle, "input_array");
            print_func = (void(*)(void*))GET_FUNCTION(lib_handle, "print_array");
            sum_func = (int(*)(void*, int, int))GET_FUNCTION(lib_handle, "sum_array_in_range");
        }
        else {
            input_func = (void(*)(void*))GET_FUNCTION(lib_handle, "input_matrix");
            print_func = (void(*)(void*))GET_FUNCTION(lib_handle, "print_matrix");
            sum_func = (int(*)(void*, int, int))GET_FUNCTION(lib_handle, "sum_matrix_in_range");
        }

        if (!input_func || !print_func || !sum_func) {
            printf("Ошибка получения функций из библиотеки!\n");
            CLOSE_LIBRARY(lib_handle);
            continue;
        }

        // Работа с выбранной структурой
        if (choice == 1) {
            int array[11];

            printf("\n--- Ввод массива ---\n");
            input_func(array);

            printf("\n--- Введенный массив ---\n");
            print_func(array);

            int X, Y;
            printf("\n--- Ввод диапазона ---\n");
            printf("Введите нижнюю границу диапазона X: ");
            scanf("%d", &X);
            printf("Введите верхнюю границу диапазона Y: ");
            scanf("%d", &Y);

            if (X > Y) {
                printf("Ошибка: X не может быть больше Y!\n");
            }
            else {
                int sum = sum_func(array, X, Y);
                printf("\n--- Результат ---\n");
                printf("Сумма элементов в диапазоне [%d, %d]: %d\n", X, Y, sum);
            }

        }
        else {
            int matrix[4][11];

            printf("\n--- Ввод матрицы ---\n");
            input_func(matrix);

            printf("\n--- Введенная матрица ---\n");
            print_func(matrix);

            int X, Y;
            printf("\n--- Ввод диапазона ---\n");
            printf("Введите нижнюю границу диапазона X: ");
            scanf("%d", &X);
            printf("Введите верхнюю границу диапазона Y: ");
            scanf("%d", &Y);

            if (X > Y) {
                printf("Ошибка: X не может быть больше Y!\n");
            }
            else {
                int sum = sum_func(matrix, X, Y);
                printf("\n--- Результат ---\n");
                printf("Сумма элементов в диапазоне [%d, %d]: %d\n", X, Y, sum);
            }
        }

        // Закрываем библиотеку после использования
        CLOSE_LIBRARY(lib_handle);
        lib_handle = NULL;

    } while (choice != 3);

    return 0;
}
