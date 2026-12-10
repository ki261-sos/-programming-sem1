#include <stdio.h>
#include <stdint.h>
#include <windows.h>

uint16_t pack_packet(uint8_t version, uint8_t payload_len, uint8_t crc);
void unpack_packet(uint16_t packet, uint8_t *version, uint8_t *payload_len, uint8_t *crc);
void print_binary16(uint16_t word);

int main(void) {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    unsigned int in_ver, in_len, in_crc;

    printf("Введіть версію протоколу (0..15): ");
    if (scanf("%u", &in_ver) != 1 || in_ver > 15) {
        printf("Помилка: версія протоколу має бути в діапазоні 0..15.\n");
        return 1;
    }

    printf("Введіть довжину корисного пакета (0..255): ");
    if (scanf("%u", &in_len) != 1 || in_len > 255) {
        printf("Помилка: довжина пакета має бути в діапазоні 0..255.\n");
        return 1;
    }

    printf("Введіть контрольну суму CRC (0..15): ");
    if (scanf("%u", &in_crc) != 1 || in_crc > 15) {
        printf("Помилка: CRC має бути в діапазоні 0..15.\n");
        return 1;
    }

    uint8_t orig_ver = (uint8_t)in_ver;
    uint8_t orig_len = (uint8_t)in_len;
    uint8_t orig_crc = (uint8_t)in_crc;

    printf("\n1. Початкові параметри:\n");
    printf("   Версія протоколу : %u\n", orig_ver);
    printf("   Довжина пакета   : %u\n", orig_len);
    printf("   Контрольна сума  : %u\n\n", orig_crc);

    uint16_t packet = pack_packet(orig_ver, orig_len, orig_crc);

    printf("2. Сформоване слово пакета (16 біт):\n");
    printf("   HEX: 0x%04X\n", packet);
    printf("   BIN: ");
    print_binary16(packet);
    printf("\n");

    uint8_t unpacked_ver = 0;
    uint8_t unpacked_len = 0;
    uint8_t unpacked_crc = 0;

    unpack_packet(packet, &unpacked_ver, &unpacked_len, &unpacked_crc);

    printf("3. Відновлені після розпакування параметри:\n");
    printf("   Версія протоколу : %u\n", unpacked_ver);
    printf("   Довжина пакета   : %u\n", unpacked_len);
    printf("   Контрольна сума  : %u\n\n", unpacked_crc);

    if (orig_ver == unpacked_ver && orig_len == unpacked_len && orig_crc == unpacked_crc) {
        printf("Перевірка: УСПІХ — усі розпаковані параметри повністю ідентичні вихідним.\n");
    } else {
        printf("Перевірка: ПОМИЛКА — дані не збігаються.\n");
    }

    return 0;
}

uint16_t pack_packet(uint8_t version, uint8_t payload_len, uint8_t crc) {
    uint16_t word = 0;
    word |= (uint16_t)(version & 0x0FU);
    word |= (uint16_t)(payload_len & 0xFFU) << 4;
    word |= (uint16_t)(crc & 0x0FU) << 12;
    return word;
}

void unpack_packet(uint16_t packet, uint8_t *version, uint8_t *payload_len, uint8_t *crc) {
    *version     = (uint8_t)(packet & 0x000FU);
    *payload_len = (uint8_t)((packet >> 4) & 0x00FFU);
    *crc         = (uint8_t)((packet >> 12) & 0x000FU);
}

void print_binary16(uint16_t word) {
    for (int i = 15; i >= 0; i--) {
        printf("%u", (word >> i) & 1U);
        if (i % 4 == 0 && i != 0) {
            printf(" ");
        }
    }
    printf("\n");
}