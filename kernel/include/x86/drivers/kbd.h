#pragma once

#define NO              0
#define ESC             0x1b

#define SHIFT           (1 << 0)
#define CTL             (1 << 1)
#define ALT             (1 << 2)

#define CAPSLOCK        (1 << 3)
#define NUMLOCK         (1 << 4)
#define SCROLLLOCK      (1 << 5)

#define E0ESC           (1 << 6)


void kbd_init();
char kbd_getc();