#include <stdio.h>
#include <stdint.h>
#include <windows.h>

uint32_t set_bit(uint32_t reg, uint8_t bit);
uint32_t clear_bit(uint32_t reg, uint8_t bit);
uint32_t toggle_bit(uint32_t reg, uint8_t bit);
uint8_t check_bit(uint32_t reg, uint8_t bit);
void print_binary(uint32_t reg);

int main(void) {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    uint32_t reg = 0x00400021;

    printf("Початковий стан регістра (0x%08X):\n", reg);
    print_binary(reg);
    printf("\n");

    printf("1. Встановлення біта 12 (set_bit):\n");
    reg = set_bit(reg, 12);
    print_binary(reg);
    printf("   Hex: 0x%08X\n\n", reg);

    printf("2. Скидання біта 0 (clear_bit):\n");
    reg = clear_bit(reg, 0);
    print_binary(reg);
    printf("   Hex: 0x%08X\n\n", reg);

    printf("3. Інвертування біта 5 (toggle_bit):\n");
    reg = toggle_bit(reg, 5);
    print_binary(reg);
    printf("   Hex: 0x%08X\n\n", reg);

    uint8_t bit22_state = check_bit(reg, 22);
    printf("4. Перевірка стану біта 22 (check_bit): %u\n", bit22_state);

    return 0;
}

uint32_t set_bit(uint32_t reg, uint8_t bit) {
    return reg | (1U << bit);
}

uint32_t clear_bit(uint32_t reg, uint8_t bit) {
    return reg & ~(1U << bit);
}

uint32_t toggle_bit(uint32_t reg, uint8_t bit) {
    return reg ^ (1U << bit);
}

uint8_t check_bit(uint32_t reg, uint8_t bit) {
    return (reg & (1U << bit)) != 0 ? 1 : 0;
}

void print_binary(uint32_t reg) {
    printf("   [31..0]: ");
    for (int i = 31; i >= 0; i--) {
        printf("%u", (reg >> i) & 1U);
        if (i % 4 == 0 && i != 0) {
            printf(" ");
        }
    }
    printf("\n");
}