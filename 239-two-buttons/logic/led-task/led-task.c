// led-task.c — задача светодиода
#include "led-task.h"          //свой заголовок первым
#include "platform/platform.h" //железо — только через platform
#include "systime/systime.h"   //время и проверка периода — из библиотеки

//пин и ГПИО-вызовы теперь знает только platform.c

static led_state_t led_state;      //текущее состояние, static = не видно снаружи
static uint32_t    period_ms;      //период в мс (для get)
static uint64_t    half_period_us; //полупериод в мкс (для сравнения с systime_us)
static uint64_t    last_toggle_us; //метка прошлого переключения
static bool        led_level;      //текущий уровень вывода

void led_task_set_state(led_state_t state) //единственная точка смены состояния
{
    led_state = state;   //запоминаем новое

    switch (led_state) {  //действие при входе
    case LED_STATE_OFF:    //вход в «выключен»
        led_level = false;  //уровень = 0
        platform_led_set(false);  //гасим
        break;
    case LED_STATE_ON:   //вход в «горит»
        led_level = true;   //уровень = 1
        platform_led_set(true);//зажигаем
        break;
    case LED_STATE_BLINK: { //вход в «мигает»
        //защита от underflow: если now < half_period_us, метка в 0
        uint64_t now = systime_us();                       //текущее время
        last_toggle_us = (now >= half_period_us)           //не уходим в прошлое до нуля
        ? (now - half_period_us)
        : 0;
        break;
    }
    }
}

led_state_t led_task_get_state(void) //чтение состояния
{
    return led_state; //возвращаем static-переменную
}

void led_task_next_state(void) //следующее состояние по кругу: OFF - ON - BLINK - OFF
{
    switch (led_state) { //смотрим, где стоим сейчас
    case LED_STATE_OFF:   //из «выключен»
        led_task_set_state(LED_STATE_ON);    //в «горит»
        break;
    case LED_STATE_ON:   //из «горит»
        led_task_set_state(LED_STATE_BLINK); //в «мигает»
        break;
    case LED_STATE_BLINK:  //из «мигает»
        led_task_set_state(LED_STATE_OFF);   //в «выключен»
        break;
    }
}

void led_task_blink(void) //!!!!долгое нажатие — в «мигает»
{
    led_task_set_state(LED_STATE_BLINK); //переводим в мигание
}


void led_task_next_period(void) //следующий период по кругу 250 -> 500 -> 1000 мс
{
    switch (period_ms) { //где стоим сейчас
    case 250:  //250
        led_task_set_period_ms(500);   //-> 500
        break;
    case 500:  //500
        led_task_set_period_ms(1000);  //-> 1000
        break;
    default:   //1000 (и всё остальное)
        led_task_set_period_ms(250);   //-> 250
        break;
    }
}


bool led_task_set_period_ms(uint32_t new_period_ms)  //установка периода
{
    if (new_period_ms == 0) {  //ноль недопустим
        return false;  //отказ
    }
    period_ms      = new_period_ms;  //запоминаем в мс
    half_period_us = (uint64_t)new_period_ms * 1000 / 2; // в мкс, приведение до умножения
    return true;  //принят
}

uint32_t led_task_get_period_ms(void)  //чтение периода
{
    return period_ms;  //возвращаем мс
}

void led_task_init(void) //инициализация, один раз из main
{
    //настройка пина переехала в platform_init()

    led_level      = false;  //начальный уровень — 0
    period_ms      = 1000;   //период 1 с по ТЗ
    half_period_us = (uint64_t)period_ms * 1000 / 2; //полупериод 500 000 мкс
    led_task_set_state(LED_STATE_BLINK);             //старт — «мигает», через set_state
}

void led_task_handle(void)  //обработчик, зовёт суперцикл
{
    switch (led_state) {  //что делать внутри состояния
    case LED_STATE_OFF:  //«выключен»
    case LED_STATE_ON:   //«горит» — обрабатываются одинаково
        break;           //вывод уже установлен при входе
    case LED_STATE_BLINK: //«мигает»
        if (systime_period_elapsed(&last_toggle_us, half_period_us)) { // пора переключать?
            led_level = !led_level;  //инвертируем уровень
            platform_led_set(led_level); // пишем в вывод
        }
        break;
    }
}