#include <stdio.h>
#include <math.h>
#include <windows.h>

#define EPS 1e-9

double calculate_polynomial(double a, double b, double c, double x);
int count_zero_crossings(double y, int reset);

int main(void) {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    double a, b, c;
    double x_start, x_end, step;

    printf("Введіть коефіцієнти полінома A, B, C через пробіл: ");
    if (scanf("%lf %lf %lf", &a, &b, &c) != 3) {
        printf("Помилка введення коефіцієнтів.\n");
        return 1;
    }

    printf("Введіть початковий X, кінцевий X та крок: ");
    if (scanf("%lf %lf %lf", &x_start, &x_end, &step) != 3 || step <= 0 || x_start > x_end) {
        printf("Помилка введення діапазону або кроку.\n");
        return 1;
    }

    count_zero_crossings(0.0, 1);

    printf("\nТабулювання полінома Y = %.2lf*X^2 + %.2lf*X + %.2lf:\n", a, b, c);
    printf("|      X       |         Y         |\n");

    int zeros_count = 0;
    for (double x = x_start; x <= x_end + EPS; x += step) {
        double y = calculate_polynomial(a, b, c, x);
        zeros_count = count_zero_crossings(y, 0);
        printf("| %12.4lf | %17.4lf |\n", x, y);
    }

    printf("Кількість проходів графіка через нуль (Y == 0): %d\n", zeros_count);

    return 0;
}

double calculate_polynomial(double a, double b, double c, double x) {
    return a * x * x + b * x + c;
}

int count_zero_crossings(double y, int reset) {
    static int zero_hits = 0;

    if (reset) {
        zero_hits = 0;
        return zero_hits;
    }

    if (fabs(y) < EPS) {
        zero_hits++;
    }

    return zero_hits;
}