#include "button-task.h" //свой заголовок первым

#include "platform/platform.h" //кнопка читается только через platform

#include "systime/systime.h"   //время — из библиотеки

#define DEBOUNCE_TIME_US  20000   //порог дребезга 20 мс в микросекундах

typedef enum { //четыре состояния машины кнопки
    BUTTON_RELEASED,    //отпущена
    BUTTON_PRESSING,    //нажатие? — ждём подтверждения 20 мс
    BUTTON_PRESSED,     //нажата — нажатие засчитано
    BUTTON_RELEASING,   //отпускание? — ждём подтверждения 20 мс
} button_state_t;       //имя типа для static-переменной

//одна машина на кнопку: массив по номеру кнопки
typedef struct {
    button_state_t        state;           //текущее состояние
    uint64_t              state_time_us;   //метка входа в текущее состояние
    uint32_t              press_count;     //счётчик подтверждённых нажатий
    button_task_callback_t callback;       //функция, которую вызовем на нажатие
} button_machine_t;

static button_machine_t buttons[PLATFORM_BUTTON_COUNT]; //две независимые машины

void button_task_init(platform_button_t button, button_task_callback_t on_press) //инициализация, один раз из main на каждую кнопку
{
    buttons[button].callback       = on_press; //что делает нажатие — решает main.c
    buttons[button].state          = BUTTON_RELEASED; //старт — отпущена
    buttons[button].state_time_us  = 0;  //метка не нужна до первого нажатия
    buttons[button].press_count    = 0;  //нажатий пока ноль
}

static void button_task_handle_one(platform_button_t button) //машина одной кнопки
{
    button_machine_t *b = &buttons[button]; //своя машина

    bool     pressed = platform_button_read(button); //читаем уровень кнопки
    uint64_t now_us  = systime_us();    //читаем часы один раз

    switch (b->state) { //переходы по таблице из ТЗ
    case BUTTON_RELEASED:   //отпущена
        if (pressed) {  //появилось нажатие
            b->state         = BUTTON_PRESSING; //в «нажатие?»
            b->state_time_us = now_us;    //запомнили время
        }
        break;

    case BUTTON_PRESSING:   //нажатие?
        if (!pressed) {     //уровень пропал — дребезг или помеха
            b->state = BUTTON_RELEASED;    //назад в «отпущена»
        } else if (now_us - b->state_time_us >= DEBOUNCE_TIME_US) { //держится 20 мс?
            b->state = BUTTON_PRESSED;   //в «нажата»
            b->press_count++;    //засчитали нажатие
            if (b->callback != NULL)  //что делает нажатие — решает main.c
                b->callback();
        }
        break;

    case BUTTON_PRESSED:    //нажата
        if (!pressed) {     //уровень пропал
            b->state         = BUTTON_RELEASING; //в «отпускание?»
            b->state_time_us = now_us;               //запомнили время
        }
        break;

    case BUTTON_RELEASING:  //отпускание?
        if (pressed) {      //снова нажата — дребезг
            b->state = BUTTON_PRESSED;  //назад в «нажата»
        } else if (now_us - b->state_time_us >= DEBOUNCE_TIME_US) { //отпущена 20 мс?
            b->state = BUTTON_RELEASED;  //в «отпущена»
        }
        break;
    }
}

void button_task_handle(void) //обработчик, зовёт суперцикл
{
    for (uint32_t i = 0; i < PLATFORM_BUTTON_COUNT; i++) { //обходим все кнопки платы
        button_task_handle_one((platform_button_t)i);
    }
}

bool button_task_is_pressed(platform_button_t button) //кнопка нажата и в «нажата», и в «отпускание?»
{
    return buttons[button].state == BUTTON_PRESSED || buttons[button].state == BUTTON_RELEASING;
}

uint32_t button_task_get_press_count(platform_button_t button) //чтение счётчика нажатий
{
    return buttons[button].press_count; //возвращаем из своей машины
}