#pragma once
#include <stdbool.h>

//номера кнопок платы: сколько кнопок — знает platform
typedef enum {
    PLATFORM_BUTTON_1,  //GP15
    PLATFORM_BUTTON_2,  //GP5
    PLATFORM_BUTTON_COUNT
} platform_button_t;

void platform_init(void); // запускает стандартный ввод-вывод и настраивает выводы

void platform_led_set(bool on);

bool platform_button_read(platform_button_t button); // нажата ли кнопка сейчас, без подавления дребезга