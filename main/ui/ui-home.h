#pragma once
#include "lvgl.h"
extern lv_obj_t* ui_home_screen;
void ui_home_screen_init(void);
void ui_home_call_event_button(uint8_t code, bool direct);