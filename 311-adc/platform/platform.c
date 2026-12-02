#include "platform/platform.h"   //свой заголовок первым

#include "pico/stdlib.h"     //stdio_init_all — единственное место проекта с SDK
#include "hardware/gpio.h"
#include "hardware/adc.h"    //функции АЦП — только здесь, в platform

//номера выводов знает только этот файл
#define LED_PIN    PICO_DEFAULT_LED_PIN
#define BUTTON_PIN 15                 //подставь свой номер из button-task.c

//вход АЦП — вывод GP26_А0, канал 0
#define ADC_PIN 26      
#define ADC_CHANNEL 0   

//опорное напряжение АЦП на плате Pico и число уровней 12-разрядного кода
#define ADC_VREF_V 3.3f 
#define ADC_LEVELS 4096 

void platform_init(void)
{
    stdio_init_all();   //USB/UART

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    gpio_init(BUTTON_PIN);
    gpio_set_dir(BUTTON_PIN, GPIO_IN);
    gpio_pull_up(BUTTON_PIN);         //кнопка замыкает на землю

    adc_init();                       //сброс и включение АЦП
    adc_gpio_init(ADC_PIN);           //вывод GP26_А0 — аналоговый вход, без цифровой части и подтяжек
}

void platform_led_set(bool on)
{
    gpio_put(LED_PIN, on);
}

bool platform_button_read(void)
{
    return !gpio_get(BUTTON_PIN);     //нажатая кнопка даёт ноль — знает только platform
}

//один отсчёт АЦП, переведённый в вольты
float platform_voltage_read(void) //новое
{
    adc_select_input(ADC_CHANNEL);              //выбрать канал 0 (GP26)
    return adc_read() * ADC_VREF_V / ADC_LEVELS; //код 0..4095 -> вольты
}

