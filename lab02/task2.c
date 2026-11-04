#include <stdio.h>
#include <math.h>
#include <windows.h>

int main(void) {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    double X, eps;
    double sum = 1.0;
    double term = 1.0;
    double exact, error;
    int n = 1;
    int iterations = 1;
    const int MAX_ITERATIONS = 100000;

    printf("Введіть значення X: ");
    if (scanf("%lf", &X) != 1) {
        printf("Помилка: введіть правильне число\n");
        return 1;
    }

    printf("Введіть точність обчислення eps: ");
    if (scanf("%lf", &eps) != 1) {
        printf("Помилка: введіть правильне число\n");
        return 1;
    }

    if (fabs(X) >= 1.0) {
        printf("Помилка: X має належати інтервалу (-1; 1)!\n");
        return 1;
    }

    if (eps <= 0.0) {
        printf("Помилка: точність має бути додатною\n");
        return 1;
    }

    while (fabs(term) >= eps) {
        if (iterations >= MAX_ITERATIONS) {
            printf("Попередження: досягнуто ліміту ітерацій\n");
            break;
        }

        n++;
        term = term * ((double)n / (n - 1)) * X;
        sum += term;
        iterations++;
    }

    exact = 1.0 / pow(1.0 - X, 2);
    error = fabs(exact - sum);

    printf("\nРезультати обчислення:\n");
    printf("Сума ряду: %.10f\n", sum);
    printf("Точне значення функції: %.10f\n", exact);
    printf("Абсолютна похибка: %.10f\n", error);
    printf("Кількість ітерацій: %d\n", iterations);

    return 0;
}