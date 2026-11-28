#include "platform/platform.h"   //свой заголовок первым

#include "pico/stdlib.h"     //stdio_init_all — единственное место проекта с SDK
#include "hardware/gpio.h"

//номера выводов знает только этот файл
#define LED_PIN     PICO_DEFAULT_LED_PIN
#define BUTTON1_PIN 15
#define BUTTON2_PIN 5

//номер вывода по номеру кнопки — знает только platform.c
static const uint button_pins[PLATFORM_BUTTON_COUNT] = {
    [PLATFORM_BUTTON_1] = BUTTON1_PIN,
    [PLATFORM_BUTTON_2] = BUTTON2_PIN,
};

void platform_init(void)
{
    stdio_init_all();                 //USB/UART

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    for (uint i = 0; i < PLATFORM_BUTTON_COUNT; i++) {
        gpio_init(button_pins[i]);
        gpio_set_dir(button_pins[i], GPIO_IN);
        gpio_pull_up(button_pins[i]); //кнопка замыкает на землю
    }
}

void platform_led_set(bool on)
{
    gpio_put(LED_PIN, on);
}

bool platform_button_read(platform_button_t button)
{
    return !gpio_get(button_pins[button]); //нажатая кнопка даёт ноль — знает только platform
}