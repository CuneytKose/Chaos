#ifndef KEYBOARD_H
#define KEYBOARD_H

#include "types.h"

/* Klavye portlari */
#define KEYBOARD_DATA_PORT   0x60  /* Scancode okuma portu */
#define KEYBOARD_STATUS_PORT 0x64  /* Durum kontrol portu */

/* Klavye baslatma ve handler */
void keyboard_init(void);

#endif /* KEYBOARD_H */
