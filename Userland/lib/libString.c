// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include <libString.h>

uint64_t strlen(const char * s) {
    uint64_t len = 0;

    while (s[len] != 0) {
        len++;
    }

    return len;
}

int strcmp(const char* s1, const char* s2) {
    int i = 0;

    while (s1[i] != 0 && s2[i] != 0) {
        if (s1[i] != s2[i]) {
            return s1[i] - s2[i];
        }
        i++;
    }

    return s1[i] - s2[i];
}

uint64_t hexToUint64(const char *str) {
    uint64_t val = 0;
    if (str[0] == '0' && (str[1] == 'x' || str[1] == 'X')) {
        str += 2;
    }
    while (*str) {
        char byte = *str++;
        if (byte >= '0' && byte <= '9') byte = byte - '0';
        else if (byte >= 'a' && byte <= 'f') byte = byte - 'a' + 10;
        else if (byte >= 'A' && byte <= 'F') byte = byte - 'A' + 10;
        else break;
        val = (val << 4) | (byte & 0xF);
    }
    return val;
}

void intToStr(uint64_t num, char *str) {
    char temp[24];
    int i = 0;
    if (num == 0) {
        str[0] = '0';
        str[1] = '\0';
        return;
    }
    while (num > 0) {
        temp[i++] = (num % 10) + '0';
        num /= 10;
    }
    int j = 0;
    while (i > 0) {
        str[j++] = temp[--i];
    }
    str[j] = '\0';
}

int absInt(int x) {
    return x < 0 ? -x : x;
}

int parseUint(const char *str, uint64_t *out) {
    if (str == 0 || *str == 0) {
        return 0;
    }
    uint64_t value = 0;
    for (; *str != 0; str++) {
        if (*str < '0' || *str > '9') {
            return 0;
        }
        value = value * 10 + (uint64_t) (*str - '0');
    }
    *out = value;
    return 1;
}