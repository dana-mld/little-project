#ifndef GPIO_DRIVER_H
#define GPIO_DRIVER_H

#include <stdbool.h>

void led_init(void);
void led_set(bool on);
void led_toggle(void);

void button_init(void);
bool button_is_pressed(void);

#endif
