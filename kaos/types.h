#ifndef TYPES_H
#define TYPES_H

/* Temel veri tipleri - standart kutuphane olmadan */
typedef unsigned char       uint8_t;
typedef unsigned short      uint16_t;
typedef unsigned int        uint32_t;
typedef signed char         int8_t;
typedef signed short        int16_t;
typedef signed int          int32_t;
typedef unsigned int        size_t;

#define NULL ((void*)0)

/* GCC 15+ (C23) bool yerlesik anahtar kelime */
#if !defined(__STDC_VERSION__) || __STDC_VERSION__ < 202311L
#define true  1
#define false 0
typedef int bool;
#endif

#endif /* TYPES_H */
