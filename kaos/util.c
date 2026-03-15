#include "util.h"

/* ============================================
 * Integer to String Donusumu
 * 
 * Algoritma:
 * 1. % 10 ile son basanagi al
 * 2. / 10 ile sayiyi kucult
 * 3. + 48 ile ASCII karaktere cevir
 * 4. Basamaklar ters sirada gelir -> Reverse yap
 * ============================================ */
void int_to_string(int value, char* buffer) {
    int i = 0;
    int is_negative = 0;

    /* Sifir ozel durumu */
    if (value == 0) {
        buffer[0] = '0';
        buffer[1] = '\0';
        return;
    }

    /* Negatif sayi kontrolu */
    if (value < 0) {
        is_negative = 1;
        value = -value;
    }

    /* Basamaklari sondan basa cikart (LIFO) */
    while (value > 0) {
        int digit = value % 10;          /* Son basamak */
        buffer[i] = digit + 48;          /* ASCII donusumu: 5 + 48 = '5' */
        i++;
        value = value / 10;              /* Sayiyi kucult */
    }

    /* Negatif isareti ekle */
    if (is_negative) {
        buffer[i] = '-';
        i++;
    }

    buffer[i] = '\0';

    /* Reverse: basamaklar ters sirada, duzelt */
    int start = 0;
    int end = i - 1;
    while (start < end) {
        char temp = buffer[start];
        buffer[start] = buffer[end];
        buffer[end] = temp;
        start++;
        end--;
    }
}

/* Bellek alanini belirli bir degerle doldur */
void* memset(void* dest, int val, size_t count) {
    uint8_t* p = (uint8_t*)dest;
    for (size_t i = 0; i < count; i++) {
        p[i] = (uint8_t)val;
    }
    return dest;
}

/* Bellek kopyalama */
void* memcpy(void* dest, const void* src, size_t count) {
    uint8_t* d = (uint8_t*)dest;
    const uint8_t* s = (const uint8_t*)src;
    for (size_t i = 0; i < count; i++) {
        d[i] = s[i];
    }
    return dest;
}

/* String uzunlugu hesapla */
int strlen(const char* str) {
    int len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

/* Iki stringi karsilastir */
int strcmp(const char* s1, const char* s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return *(uint8_t*)s1 - *(uint8_t*)s2;
}
