#pragma once
#include "main.h"
#include "lvgl.h"
#include "I18N/kp.h"
#include "font/font.h"
#include "ui-helpers.h"

#define SCREEN_WIDTH				480
#define SCREEN_HEIGHT				320
#define SCREEN_PIXEL_SIZE			2
#define SCREEN_LINE_PIXCELS			SCREEN_WIDTH * SCREEN_PIXEL_SIZE

#define UI_BACKGROUND_COLOR			0x0
#define UI_BORDER_COLOR				0x023389
#define MENU_BACKGROUND_COLOR		0xffffff

#define TITLEBAR_BACKGROUND_COLOR	0x0B72AB
#define TITLEBAR_FORE_COLOR			0xFFFFFF
#define TITLEBAR_HEIGHT				30
#define PAGE_BACKGROUND_COLOR		0x222222
#define BUTTON_BACKGROUND_COLOR		0x0B72AB

#define INFO_COLOR					0x284700
#define WARNING_COLOR				0xEEBA34
#define ERROR_COLOR					0xEE3455


#define UI_PANEL_BACGROUND_COLOR		0x111111
#define UI_BUTTON_NORMAL_BR_COLOR		0x023389
#define UI_BUTTON_NORMAL_BG_COLOR		0x052A93
#define UI_BUTTON_NORMAL_FG_COLOR		0xFFFFFF
#define UI_BUTTON_ACTIVE_BR_COLOR		0x0765A5
#define UI_BUTTON_ACTIVE_BG_COLOR		0x0C7AE8
#define UI_BUTTON_ACTIVE_FG_COLOR		0xFFFFFF
#define UI_BUTTON_DISABLE_BG_COLOR		0x383838
#define UI_BUTTON_DISABLE_FG_COLOR		0x888888

#define UI_BUTTON_YELLOW_BG_COLOR		0xffff00
#define UI_BUTTON_YELLOW_FG_COLOR		0x000000

#define UI_MENU_ACTIVE_ITEM_COLOR	0xF30505
#define UI_MENU_NORMAL_ITEM_COLOR	0x494949
#define UI_TEXTAREA_BORDER_COLOR	0x5DA105

#define UI_CHECK_ACTIVE_COLOR		0xF30505
#define UI_CHECK_NONACTIVE_COLOR	0x494949	

#define UI_DEFAULT_BUTTON_WIDTH 80
#define UI_DEFAULT_BUTTON_HEIGHT 35
#define UI_GAP 5
#define SETTINGS_LINE_SPACE 45

typedef enum
{
	MESSAGEBOX_WARNING,
	MESSAGEBOX_INFO,
	MESSAGEBOX_ERROR,
}MESSAGEBOX_TYPE;

typedef enum
{
	UI_BTN_HOME = 100,
	UI_BTN_CLEAR,
	UI_BTN_SWAP,
	UI_BTN_FN,
}UI_BUTTON_TYPE;
typedef enum
{
	SCREEN_HOME,
	SCREEN_SETTINGS,
	SCREEN_CAMERA,
	SCREEN_SWITCH,
	SCREEN_SDCARD,
	SCREEN_WIFI,
	SCREEN_SENSORS,
}SCREEN_TYPE;



#define UI_PCT_PANEL_BG_COLOR			0x0A1F00
#define UI_PCT_PANEL_BORDER_COLOR		0x194C01
#define UI_PCT_PANEL_FG_COLOR			0x6DFF13
#define UI_PCT_PANEL_DIAG_BORDER_COLOR	0x621801
#define UI_PCT_PANEL_DIAG_BG_COLOR		0x300000
#define UI_PCT_PANEL_DIAG_FG_COLOR		0xFF0000

#define UI_PCT_BTN_BG_NORMAL_COLOR				0x0A1F00
#define UI_PCT_BTN_BG_ACTIVE_COLOR				0x164102
#define UI_PCT_BTN_FG_NORMAL_COLOR				0x6DFF13
#define UI_PCT_BTN_FG_DISALBE_COLOR				0x717171

#define UI_LOG_MAX_LINE 20
#define UI_LOG_MAX_LINE_CHARS 80

#define UI_SEND_COLOR			0xFF0000
#define UI_RECEIVE_COLOR		0xFFFFFF

extern char ui_temp_string[];
extern uint8_t ui_initialized;
extern lv_obj_t * keyboard;
extern lv_obj_t* clear_obj;

extern bool ui_request_update;
extern uint8_t ui_request_screen_id, ui_request_button_id;

void InitUI(void);

lv_obj_t* ui_create_screen();
lv_obj_t* ui_create_titlebar(lv_obj_t* screen, uint32_t color);
lv_obj_t* ui_create_label(lv_obj_t* parent, const char* text, const lv_font_t* font);
lv_obj_t* ui_create_button(lv_obj_t* parent,
	const char* text,
	uint16_t w,
	uint16_t h, 
	uint16_t radius,
	const lv_font_t* font,
	lv_event_cb_t event_button_handler,
	void* event_data);
lv_obj_t* ui_create_panel(lv_obj_t* parent, uint32_t color, bool scrollable);
lv_obj_t* ui_create_textarea(lv_obj_t* parent, uint8_t w, uint8_t h, bool mulitiline);
void ui_transform_screen(uint8_t screen, lv_scr_load_anim_t anim, uint16_t time);
void ui_show_messagebox(MESSAGEBOX_TYPE type, const char* msg, uint16_t delay);
void ui_event_go_home_cb(lv_event_t* e);
void ui_event_edit_cb(lv_event_t* e);
void ui_create_pct_title(lv_obj_t* parent, uint8_t screen);
void ui_event_title_button_cb(lv_event_t* e);

void ui_back_event_cb(lv_event_t * e);