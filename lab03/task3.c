#include <stdio.h>
#include <windows.h>

#define MAX_LEN 256

int main(void) {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    char str[MAX_LEN + 1];

    printf("Введіть рядок (до %d символів): ", MAX_LEN);
    if (fgets(str, sizeof(str), stdin) == NULL) {
        printf("Помилка зчитування рядка.\n");
        return 1;
    }

    int i = 0;
    while (str[i] != '\0') {
        if (str[i] == '\n') {
            str[i] = '\0';
            break;
        }
        i++;
    }

    int found = 0;
    char repeated_char = '\0';
    int repeat_count = 1;

    for (int j = 0; str[j] != '\0'; j++) {
        if (str[j + 1] != '\0' && str[j] == str[j + 1]) {
            repeat_count++;
            if (repeat_count >= 3) {
                found = 1;
                repeated_char = str[j];
                break;
            }
        } else {
            repeat_count = 1;
        }
    }

    printf("\nОброблений рядок: \"%s\"\n", str);
    if (found) {
        printf("Результат: ТАК, рядок містить символ '%c', що повторюється три або більше разів поспіль.\n", repeated_char);
    } else {
        printf("Результат: НІ, у рядку немає символів, що повторюються три або більше разів поспіль.\n");
    }

    return 0;
}
