#pragma once
#include "main.h"
#include "ui.h"

typedef struct
{
	lv_obj_t* status;
	lv_obj_t* connect;
	lv_obj_t* frame;
}UI_CAMERA_OBJ;
extern lv_obj_t* ui_camera_screen;

void ui_camera_screen_init();
void ui_camera_update_frame();
