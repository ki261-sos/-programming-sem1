#include <stdio.h>
#include <math.h>
#include <windows.h>

int main(void) {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    double X_start, X_end, dX, X, Y;

 printf("Введіть початок відрізка X_start: ");
    if (scanf("%lf", &X_start) != 1) {
        printf("Помилка: введіть число\n");
        return 1;
    }

    printf("Введіть кінець відрізка X_end: ");
    if (scanf("%lf", &X_end) != 1) {
        printf("Помилка: введіть число\n");
        return 1;
    }

    printf("Введіть крок табулювання dX: ");
    if (scanf("%lf", &dX) != 1) {
        printf("Помилка: введіть число!\n");
        return 1;
    }

    if (X_start >= X_end || dX <= 0) {
        printf("Помилка: X_start має бути меншим за X_end\n");
        return 1;
    }

    printf("|        X         |        Y        |\n");

    for (X = X_start; X <= X_end + dX * 1e-9; X += dX) {
        if (X <= -1) {
            Y = X + 1;
        } else if (X < 1) {
            Y = 1 - X * X;
        } else {
            Y = X - 1;
        }

        printf("| %10.2f | %14.4f |\n", X, Y);
    }


    return 0;
}