#include "ui.h"
#include "ui-camera.h"
#include "camera/camera.h"
lv_obj_t* ui_camera_screen;

LV_FONT_DECLARE(wkgothic_16);

UI_CAMERA_OBJ ui_camera_obj;
void ui_camera_update_timer(lv_timer_t* timer) {
	
	if (!lv_obj_is_visible(ui_camera_screen)) return;
	sprintf(ui_temp_string, "IP=%s %s Rev:%d", systemconfig.camera.server_ip, camera_obj.connected ? _("Connected") : _("Disconnected"), (int)camera_obj.total_rev);
	lv_label_set_text(ui_camera_obj.status, ui_temp_string);
	sprintf(ui_temp_string,
		"frams=%d frame_size=%d: %d",
		(int)camera_obj.total_frame,
		(int)camera_obj.frame_size,
		(int)camera_obj.frame_r_size); 
	lv_label_set_text(ui_camera_obj.status, ui_temp_string);
	
	bool status = lv_obj_has_state(ui_camera_obj.connect, LV_STATE_CHECKED);
	if (camera_obj.connected != status)
	{
		ui_helpers_set_switch_value(ui_camera_obj.status, camera_obj.connected);
	}
}

void ui_camera_switch_event_cb(lv_event_t* e) 
{
	lv_obj_t* obj = lv_event_get_target(e);
	bool status = lv_obj_has_state(obj, LV_STATE_CHECKED);
	if (obj == ui_camera_obj.connect)
	{
		if (status) camera_connect();
		else camera_disconnect();
	}
}

void ui_camera_screen_init()
{
	ui_camera_screen = ui_create_screen();
	
	uint16_t x = 5, y = 5;
	lv_obj_t* obj;
	
	obj = ui_create_button(ui_camera_screen, LV_SYMBOL_LEFT, UI_DEFAULT_BUTTON_HEIGHT, UI_DEFAULT_BUTTON_HEIGHT, 3, &lv_font_montserrat_20, ui_back_event_cb, NULL);
	ui_helpers_button_set_opa(obj, 0);
	ui_helpers_button_color(obj, UI_BUTTON_ACTIVE_BG_COLOR, 0x00ffff);
	lv_obj_set_pos(obj, x + 2, y);
	
	obj = ui_create_label(ui_camera_screen, "", &wkgothic_16);
	ui_camera_obj.status = obj;
	lv_obj_set_size(obj, 350, 25);
	lv_obj_set_pos(obj, 50, 2);
	
	obj = ui_create_label(ui_camera_screen, "", &wkgothic_16);
	ui_camera_obj.frame = obj;
	lv_obj_set_size(obj, 350, 25);
	lv_obj_set_pos(obj, 50, 30);
	
	obj = lv_switch_create(ui_camera_screen);
	ui_camera_obj.connect = obj;
	lv_obj_add_event_cb(obj, ui_camera_switch_event_cb, LV_EVENT_VALUE_CHANGED, NULL);
	lv_obj_align(obj, LV_ALIGN_TOP_RIGHT, 0, 0);
	
	obj = lv_img_create(ui_camera_screen);
	ui_camera_obj.frame = obj;
	lv_obj_center(obj);	
	lv_timer_create(ui_camera_update_timer, 100, NULL);
}

void ui_camera_update_frame()
{
	lv_img_dsc_t image_dsc = {
		.header = {
			.always_zero = 0,
			// Mandatory for a valid descriptor
				.w = 320,
			// width of the image
				.h = 240,
		},
		// height of the image
		.data_size = camera_obj.frame_size,
		.data = (const uint8_t *)camera_frame_buffer,
		// The camera frame buffer
	};

	if (image_dsc.data) {
		lv_img_set_src(ui_camera_obj.frame, &image_dsc);
	}
	lv_refr_now(NULL);
}