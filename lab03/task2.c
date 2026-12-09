#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

#define N 5
#define MIN_VAL -50
#define MAX_VAL 50

int main(void) {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    int matrix[N][N];

    srand((unsigned int)time(NULL));

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            matrix[i][j] = rand() % (MAX_VAL - MIN_VAL + 1) + MIN_VAL;
        }
    }

    printf("Вихідна квадратна матриця (%dx%d):\n", N, N);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%6d", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");

    int max_diag = matrix[0][0];
    int max_i = 0;
    int max_j = 0;

    printf("Елементи на діагоналях:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i == j || i + j == N - 1) {
                printf("matrix[%d][%d] = %d\n", i, j, matrix[i][j]);
                if (matrix[i][j] > max_diag) {
                    max_diag = matrix[i][j];
                    max_i = i;
                    max_j = j;
                }
            }
        }
    }

    printf("\nМаксимальний елемент на діагоналях: %d (позиція [%d][%d])\n", max_diag, max_i, max_j);

    if (N % 2 != 0) {
        int mid = N / 2;
        printf("Елемент на перетині обох діагоналей (центр): matrix[%d][%d] = %d\n\n", mid, mid, matrix[mid][mid]);
    }

    printf("Матриця з виділеними діагоналями (інші елементи обнулено):\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i != j && i + j != N - 1) {
                matrix[i][j] = 0;
            }
            printf("%6d", matrix[i][j]);
        }
        printf("\n");
    }

    return 0;
}