#ifndef UTIL_H
#define UTIL_H

#include "types.h"

/* Sayi -> String donusumu */
void int_to_string(int value, char* buffer);

/* Temel bellek ve string fonksiyonlari */
void* memset(void* dest, int val, size_t count);
void* memcpy(void* dest, const void* src, size_t count);
int strlen(const char* str);
int strcmp(const char* s1, const char* s2);

#endif /* UTIL_H */
