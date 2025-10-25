#pragma once
#include "lvgl.h"

enum
{
	UI_SETTINGS_WIFI,
	UI_SETTINGS_CAMERA,
	UI_SETTINGS_SERIAL,
	UI_SETTINGS_INFO,
	UI_SETTINGS_RESET,
	UI_SETTINGS_SAVE,
};
typedef struct
{
	lv_obj_t* panel;
	lv_obj_t* status;
	lv_obj_t* ssd;
	lv_obj_t* pwd;
	lv_obj_t* ip;
	
}UI_SETTINGS_WIFI_OBJ;

typedef struct
{
	lv_obj_t* panel;
	lv_obj_t* status;
	lv_obj_t* ip;
	lv_obj_t* stream_port;
	lv_obj_t* control_port;
}UI_SETTINGS_CAMERA_OBJ;

typedef struct
{
	lv_obj_t* panel;
}UI_SETTINGS_SERIAL_OBJ;

typedef struct
{
	lv_obj_t* panel;
	
}UI_SETTINGS_INFO_OBJ;
typedef struct
{
	UI_SETTINGS_WIFI_OBJ wifi;
	UI_SETTINGS_CAMERA_OBJ camera;
	UI_SETTINGS_SERIAL_OBJ serial;
	UI_SETTINGS_INFO_OBJ info;
	uint8_t selected_view_id;
	lv_obj_t* sub_menu_wifi;
	lv_obj_t* sub_menu_camera;
	lv_obj_t* sub_menu_serial;
	lv_obj_t* sub_menu_info;
}UI_SETTINGS_OBJ;

extern lv_obj_t* ui_settings_screen;
void ui_settings_screen_init(void);