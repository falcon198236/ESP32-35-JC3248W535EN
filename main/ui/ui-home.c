#include "ui.h"
#include "ui-home.h"
#include "ui-sdcard.h"
#include "../sd-card/sd-card.h"

LV_FONT_DECLARE(wkgothic_16);

lv_obj_t* ui_home_screen;

#define BUTTON_WIDTH	99
#define BUTTON_HEIGHT	72



static void ui_home_event_tranform_screen_cb(lv_event_t* e)
{
	uint8_t code = (uint8_t)(int)e->user_data;
	ui_transform_screen(code, LV_SCR_LOAD_ANIM_MOVE_BOTTOM, 300);
}
lv_obj_t* ui_home_create_button(lv_obj_t* parent, const lv_img_dsc_t* img, const lv_img_dsc_t* icon, char* text)
{
	lv_obj_t* btn = lv_obj_create(parent);
	lv_obj_clear_flag(btn, LV_OBJ_FLAG_SCROLLABLE); /// Flags
	lv_obj_set_style_border_width(btn, 0, LV_PART_MAIN);
	lv_obj_set_style_pad_all(btn, 0, LV_PART_MAIN);
	
	lv_obj_t* obj = lv_img_create(btn);
	lv_img_set_src(obj, img);
	lv_obj_set_pos(obj, 0,0);
	if (icon)
	{
		obj = lv_img_create(btn);
		lv_img_set_src(obj, icon);
		lv_obj_align(obj, LV_ALIGN_TOP_RIGHT, -5, 8);	
	}
	obj = lv_label_create(btn);
	lv_label_set_text(obj, text);
	lv_obj_set_style_text_font(obj, &wkgothic_16, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_align(obj, LV_ALIGN_BOTTOM_MID, 0, -5);
	lv_obj_set_size(btn, BUTTON_WIDTH, BUTTON_HEIGHT);
	return btn;
}

void ui_home_screen_init(void)
{	
	LV_IMG_DECLARE(btnhome_01);
	LV_IMG_DECLARE(btnhome_02);
	LV_IMG_DECLARE(btnhome_03);
	LV_IMG_DECLARE(btnhome_04);
	LV_IMG_DECLARE(btnhome_05);
	LV_IMG_DECLARE(btnhome_06);
	LV_IMG_DECLARE(btnhome_07);
	LV_IMG_DECLARE(btnhome_08);
	LV_IMG_DECLARE(settings);
	//LV_IMG_DECLARE(variables);
	LV_IMG_DECLARE(folder);
	
	ui_home_screen = lv_obj_create(NULL);
	lv_obj_clear_flag(ui_home_screen, LV_OBJ_FLAG_SCROLLABLE); /// Flags
	lv_obj_set_style_bg_color(ui_home_screen, lv_color_hex(UI_BACKGROUND_COLOR), LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui_home_screen, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
	uint16_t x = 20, y = 120, gap_x = 10;
	lv_obj_t* obj;
	obj = ui_home_create_button(ui_home_screen, &btnhome_01, &settings, "설정");
	lv_obj_add_event_cb(obj, ui_home_event_tranform_screen_cb, LV_EVENT_CLICKED, (void*)SCREEN_SETTINGS);
	lv_obj_set_pos(obj, x, y);
	
	x += BUTTON_WIDTH + gap_x;
	obj = ui_home_create_button(ui_home_screen, &btnhome_02, &folder, "카메라");
	lv_obj_add_event_cb(obj, ui_home_event_tranform_screen_cb, LV_EVENT_CLICKED, (void*)SCREEN_CAMERA);
	lv_obj_set_pos(obj, x, y);

	x += BUTTON_WIDTH + gap_x;
	obj = ui_home_create_button(ui_home_screen, &btnhome_03, NULL, "수감부");
	lv_obj_add_event_cb(obj, ui_home_event_tranform_screen_cb, LV_EVENT_CLICKED, (void*)SCREEN_SENSORS);
	lv_obj_set_pos(obj, x, y);
	
	x += BUTTON_WIDTH + gap_x;
	obj = ui_home_create_button(ui_home_screen, &btnhome_04, NULL, "스위치");
	lv_obj_add_event_cb(obj, ui_home_event_tranform_screen_cb, LV_EVENT_CLICKED, (void*)SCREEN_SWITCH);
	lv_obj_set_pos(obj, x, y);
}