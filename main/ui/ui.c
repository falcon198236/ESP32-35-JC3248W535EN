#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "ui.h"
#include "ui-helpers.h"
#include "ui-splash.h"
#include "ui-home.h"
#include "ui-settings.h"
#include "ui-sdcard.h"
#include "ui-wifi.h"
#include "ui-camera.h"

LV_FONT_DECLARE(wkgothic_16);

lv_obj_t * keyboard;
lv_obj_t* msgbox;
lv_obj_t* msgbox_label;
uint8_t ui_initialized = 0;
char ui_temp_string[256];
uint8_t ui_current_screen = SCREEN_HOME;
void ui_gesture_event_handler(lv_event_t * e)
{
	lv_dir_t gesture_dir = lv_indev_get_gesture_dir(lv_indev_get_act());

	switch (gesture_dir) {
	case LV_DIR_LEFT:
		break;

	case LV_DIR_RIGHT:
		break;

	case LV_DIR_TOP:
		if (ui_current_screen == SCREEN_HOME) break;
		ui_transform_screen(SCREEN_HOME, LV_SCR_LOAD_ANIM_OVER_TOP, 100);
		break;

	case LV_DIR_BOTTOM:
		break;
	}
}

void ui_back_event_cb(lv_event_t * e)
{
	ui_transform_screen(SCREEN_HOME, LV_SCR_LOAD_ANIM_OVER_TOP, 100);
}
lv_obj_t* ui_create_screen()
{
	lv_obj_t* screen = lv_obj_create(NULL);
	lv_obj_clear_flag(screen, LV_OBJ_FLAG_SCROLLABLE); /// Flags
	lv_obj_set_style_bg_color(screen, lv_color_hex(UI_BACKGROUND_COLOR), LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(screen, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
	
	lv_obj_add_event_cb(screen, ui_gesture_event_handler, LV_EVENT_GESTURE, NULL);
	return screen;
}

lv_obj_t* ui_create_titlebar(lv_obj_t* screen, uint32_t color)
{
	lv_obj_t* titlebar = lv_obj_create(screen);	
	lv_obj_clear_flag(titlebar, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE); /// Flags
	lv_obj_set_style_border_width(titlebar, 0, LV_PART_MAIN);
	lv_obj_set_style_radius(titlebar, 0, LV_PART_MAIN);
	lv_obj_set_width(titlebar, LV_PCT(100));
	lv_obj_set_height(titlebar, 40); 
	lv_obj_set_style_bg_color(titlebar, lv_color_hex(color), LV_PART_MAIN);
	lv_obj_align(titlebar, LV_ALIGN_TOP_MID, 0, 0);
	
	
	lv_obj_t* button = ui_create_button(screen, LV_SYMBOL_HOME, 40, 40, 2, &lv_font_montserrat_20, ui_event_go_home_cb, NULL);
	ui_helpers_button_color(button, color, UI_BUTTON_NORMAL_FG_COLOR);
	lv_obj_align(button, LV_ALIGN_TOP_LEFT, 10, 0);
	return titlebar;
}

lv_obj_t* ui_create_label(lv_obj_t* parent, const char* text, const lv_font_t* font)
{
	lv_obj_t* obj = lv_label_create(parent);	
	lv_obj_set_width(obj, LV_SIZE_CONTENT); /// 1
	lv_obj_set_height(obj, LV_SIZE_CONTENT); /// 1
	lv_label_set_recolor(obj, true);	
	lv_label_set_text_fmt(obj, "%s", text);	
	lv_obj_set_style_text_font(obj, font, LV_PART_MAIN);
	return obj;
}

lv_obj_t* ui_create_panel(lv_obj_t* parent, uint32_t color, bool scrollable)
{
	lv_obj_t* panel = lv_obj_create(parent);
	lv_obj_set_style_pad_all(panel, 0, LV_PART_MAIN);
	lv_obj_set_style_border_width(panel, 0, LV_PART_MAIN);
	if (!scrollable)
	{
		lv_obj_clear_flag(panel, LV_OBJ_FLAG_SCROLLABLE);
	}
	lv_obj_set_style_bg_color(panel, lv_color_hex(color), LV_PART_MAIN);
	return panel;
}

lv_obj_t* ui_create_textarea(lv_obj_t* parent, uint8_t w, uint8_t h, bool mulitiline)
{
	lv_obj_t* obj = lv_textarea_create(parent);
	// lv_obj_set_style_border_color(obj, lv_color_hex(UI_BORDER_COLOR), LV_PART_MAIN);
	lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN);
	lv_textarea_set_one_line(obj, mulitiline);
	lv_obj_set_style_pad_all(obj, 8, LV_PART_MAIN);
	lv_obj_set_size(obj, w, h);
	lv_obj_add_event_cb(obj, ui_event_edit_cb, LV_EVENT_ALL, NULL);
	return obj;
}
void ui_textarea_set_readonly(lv_obj_t* obj, bool b)
{
	lv_textarea_set_cursor_click_pos(obj, !b); // Disable cursor positioning by click
	if (b)
	{
		lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE); // D	
	}
	else
	{
		lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE); // D	
	}
	
	
}

lv_obj_t* ui_create_button(lv_obj_t* parent,
	const char* text,
	uint16_t w,
	uint16_t h, 
	uint16_t radius,
	const lv_font_t* font,
	lv_event_cb_t event_button_handler, 
	void* event_data)
{
	lv_obj_t* button = lv_btn_create(parent);
	
	lv_obj_set_width(button, w); /// 1
	lv_obj_set_height(button, h); /// 1
	lv_obj_add_flag(button, LV_OBJ_FLAG_EVENT_BUBBLE);
	lv_obj_set_style_radius(button, radius, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(button, lv_color_hex(UI_BUTTON_NORMAL_BG_COLOR), LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(button, 128, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_pad_all(button, 1, LV_PART_MAIN);
	lv_obj_set_style_border_width(button, 1, LV_PART_MAIN);
	lv_obj_set_style_border_color(button, lv_color_hex(UI_BUTTON_NORMAL_BR_COLOR), LV_PART_MAIN);
	
	
	lv_obj_t* label = lv_label_create(button);	
	//lv_obj_set_width(label, w-4); /// 1
	//lv_obj_set_pos(label, 0, 0);
	//lv_obj_set_height(label, h); /// 1
	lv_obj_center(label);
	//lv_obj_set_align(label, LV_ALIGN_CENTER);
	
	lv_obj_set_style_text_color(label, lv_color_hex(UI_BUTTON_NORMAL_FG_COLOR), LV_PART_MAIN);
	lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, 0);
	
	//lv_label_set_recolor(label, true);
	lv_label_set_text_fmt(label, text);
	lv_obj_set_style_text_font(label, font, LV_PART_MAIN | LV_STATE_DEFAULT);
	if (event_button_handler)	lv_obj_add_event_cb(button, event_button_handler, LV_EVENT_CLICKED, event_data);	
	lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);
	
	return button;
}



void messagebox_delay_timer(lv_timer_t * timer)
{
	lv_obj_t* msgbox = (lv_obj_t*)timer->user_data;
	lv_obj_add_flag(msgbox, LV_OBJ_FLAG_HIDDEN);
}

void ui_show_messagebox(MESSAGEBOX_TYPE type, const char* msg, uint16_t delay)
{
	lv_color_t color = lv_color_hex(INFO_COLOR);
	if (type == MESSAGEBOX_WARNING) {
		color = lv_color_hex(WARNING_COLOR);
	}
	else if (type == MESSAGEBOX_ERROR) {
		color = lv_color_hex(ERROR_COLOR);
	}
	else {
		
	}
	lv_obj_set_style_bg_color(msgbox, color, LV_PART_MAIN);
	lv_label_set_text(msgbox_label, msg);
	
	if (delay > 0)
	{	
		lv_timer_t * timer = lv_timer_create(messagebox_delay_timer, delay, msgbox);
		lv_timer_set_repeat_count(timer, 1);		
	}
	lv_obj_set_width(msgbox, LV_SIZE_CONTENT);
	lv_obj_clear_flag(msgbox, LV_OBJ_FLAG_HIDDEN);
}
void ui_create_messagebox()
{
	msgbox = lv_obj_create(lv_scr_act());
	lv_obj_clear_flag(msgbox, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE); /// Flags
	lv_obj_set_style_border_width(msgbox, 0, LV_PART_MAIN);
	lv_obj_set_style_bg_opa(msgbox, 200, LV_PART_MAIN);
	lv_obj_set_size(msgbox, LV_PCT(60), 50);
	msgbox_label = ui_create_label(msgbox, (char*)"", &wkgothic_16);
	lv_obj_center(msgbox);	
	lv_obj_add_flag(msgbox, LV_OBJ_FLAG_HIDDEN);
}
void ui_transform_screen(uint8_t screen, lv_scr_load_anim_t anim, uint16_t time)
{
	if (lv_obj_is_visible(keyboard)) lv_obj_add_flag(keyboard, LV_OBJ_FLAG_HIDDEN);
	if (lv_obj_is_visible(msgbox)) lv_obj_add_flag(msgbox, LV_OBJ_FLAG_HIDDEN);
	lv_obj_t* active_screen;
	switch (screen)
	{
	case SCREEN_HOME:
		active_screen = ui_home_screen;
		break;
	case SCREEN_SDCARD:
		active_screen = ui_sdcard_screen;
		break;
	case SCREEN_CAMERA:
		active_screen = ui_camera_screen;
		break;
	case SCREEN_SETTINGS:
		active_screen = ui_settings_screen;
		break;
	case SCREEN_WIFI:
		active_screen = ui_wifi_screen;
		break;
	}
	lv_obj_set_parent(keyboard, active_screen);
	lv_obj_set_parent(msgbox, active_screen);	
	ui_current_screen = screen;
	lv_scr_load_anim(active_screen, anim, time, 0, false);
	
}

void ui_event_go_home_cb(lv_event_t* e)
{
	ui_transform_screen(SCREEN_HOME, LV_SCR_LOAD_ANIM_OVER_TOP, 300);
}

void ui_event_edit_cb(lv_event_t* e)
{
	lv_event_code_t code = lv_event_get_code(e);
	lv_obj_t * obj = lv_event_get_target(e);
	int mode = (int)lv_event_get_user_data(e);
	if (code == LV_EVENT_CLICKED || code == LV_EVENT_FOCUSED)
	{
		if (keyboard != NULL)
		{
			lv_keyboard_set_textarea(keyboard, obj);
			if(mode)
			{
				lv_keyboard_set_mode(keyboard, LV_KEYBOARD_MODE_NUMBER);
			}
			else
			{
				lv_keyboard_set_mode(keyboard, LV_KEYBOARD_MODE_TEXT_LOWER);
			}
			lv_obj_clear_flag(keyboard, LV_OBJ_FLAG_HIDDEN);
		}
	}	
	else if (code == LV_EVENT_READY)
	{
		void* value = (void*)lv_obj_get_user_data(obj);
		lv_obj_add_flag(keyboard, LV_OBJ_FLAG_HIDDEN);
		if (value) {
			if (mode)
			{
				int p = atoi(lv_textarea_get_text(obj));
				memcpy(value, &p, 4);
			}
			else
			{
				strcpy((char*)value, lv_textarea_get_text(obj));	
			}
		}
	}
}


void ui_update_timer(lv_timer_t * timer)
{
	
}
void InitUI( void )
{
	lv_disp_t *dispp = lv_disp_get_default();
	lv_theme_t *theme = lv_theme_default_init(dispp, lv_palette_main(LV_PALETTE_BLUE), lv_palette_main(LV_PALETTE_RED), true, LV_FONT_DEFAULT);
    lv_disp_set_theme(dispp, theme);
	ui_splash_screen_init();
	ui_home_screen_init();
	ui_settings_screen_init();
	ui_sdcard_screen_init();
	ui_wifi_screen_init();
	ui_camera_screen_init();

	keyboard = lv_keyboard_create(ui_home_screen);
	lv_obj_add_flag(keyboard, LV_OBJ_FLAG_HIDDEN);
	ui_create_messagebox();
	
	lv_scr_load_anim(ui_splash_screen, LV_SCR_LOAD_ANIM_FADE_ON, 300, 0, false);
	ui_initialized = 1;	
    //lv_disp_load_scr(ui_main_screen);
	
	// Switch to the main application if OTA has not been started
	vTaskDelay(pdMS_TO_TICKS(2000));
	
	lv_scr_load_anim(ui_home_screen, LV_SCR_LOAD_ANIM_FADE_ON, 300, 0, false);
	lv_timer_create(ui_update_timer, 200, NULL);
}


