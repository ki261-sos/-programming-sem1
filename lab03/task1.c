#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

#define SIZE 15
#define MIN_VAL -50
#define MAX_VAL 50

int main(void) {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    int arr[SIZE];

    srand((unsigned int)time(NULL));

    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % (MAX_VAL - MIN_VAL + 1) + MIN_VAL;
    }

    printf("Вихідний масив:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%4d", arr[i]);
    }
    printf("\n\n");

    for (int i = 0; i < SIZE / 2; i++) {
        int temp = arr[i];
        arr[i] = arr[SIZE - 1 - i];
        arr[SIZE - 1 - i] = temp;
    }

    printf("Масив після реверсу:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%4d", arr[i]);
    }
    printf("\n");

    return 0;
}