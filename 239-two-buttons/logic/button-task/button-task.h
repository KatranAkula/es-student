#pragma once

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>  //NULL для типа callback

#include "platform/platform.h" //platform_button_t — сколько кнопок, знает platform

//что вызвать при нажатии кнопки — решает main.c
typedef void (*button_task_callback_t)(void);

// КАК БЫЛО: void button_task_init(platform_button_t button, button_task_callback_t on_press); //инициализация, один раз из main на каждую кнопку
void button_task_init(platform_button_t button, button_task_callback_t on_short, button_task_callback_t on_long); //инициализация: on_short — короткое, on_long — долгое (NULL — долгого нет)

void button_task_handle(void); //обработчик, зовёт суперцикл на каждой итерации

bool button_task_is_pressed(platform_button_t button); //кнопка нажата?
uint32_t button_task_get_press_count(platform_button_t button); //число подтверждённых нажатий