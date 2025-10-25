#include "ui.h"
#include "ui-home.h"
#include "ui-settings.h"
#include "ui-sdcard.h"
#include "sd-card/sd-card.h"
#include "wifi/wifi.h"

LV_FONT_DECLARE(wkgothic_20);
LV_FONT_DECLARE(wkgothic_16);

lv_obj_t* ui_settings_screen;

UI_SETTINGS_OBJ ui_settings;

void ui_settings_show_panel(uint8_t view_id, bool visible)
{
	lv_obj_t* panel;
	lv_obj_t* sub_btn;
	switch (view_id)
	{
	case UI_SETTINGS_WIFI:
		panel = ui_settings.wifi.panel;
		sub_btn = ui_settings.sub_menu_wifi;
		break;
	case UI_SETTINGS_CAMERA:
		panel = ui_settings.camera.panel;
		sub_btn = ui_settings.sub_menu_camera;
		break;
	case UI_SETTINGS_SERIAL:
		panel = ui_settings.serial.panel;
		sub_btn = ui_settings.sub_menu_serial;
		break;
	case UI_SETTINGS_INFO:
		panel = ui_settings.info.panel;
		sub_btn = ui_settings.sub_menu_info;
		break;
	}
	if (visible) {
		lv_obj_clear_flag(panel, LV_OBJ_FLAG_HIDDEN);
		lv_obj_set_style_border_color(sub_btn, lv_color_hex(UI_BUTTON_ACTIVE_BR_COLOR), LV_PART_MAIN);
	}
	else {
		lv_obj_add_flag(panel, LV_OBJ_FLAG_HIDDEN);
		lv_obj_set_style_border_color(sub_btn, lv_color_hex(UI_BUTTON_NORMAL_BR_COLOR), LV_PART_MAIN);
	}	
}
void ui_settings_save()
{
	strcpy((char*)systemconfig.wifi.ssid, lv_textarea_get_text(ui_settings.wifi.ssd));
	strcpy((char*)systemconfig.wifi.password, lv_textarea_get_text(ui_settings.wifi.pwd));
	strcpy((char*)systemconfig.camera.server_ip, lv_textarea_get_text(ui_settings.camera.ip));
	systemconfig.camera.stream_port = ui_helpers_textarea_get_nmuber(ui_settings.camera.stream_port);
	systemconfig.camera.ctrl_port = ui_helpers_textarea_get_nmuber(ui_settings.camera.control_port);
	systemconfig.camera.status = ui_helpers_get_switch_value(ui_settings.camera.status);
	save_configuration();
	ui_show_messagebox(MESSAGEBOX_INFO, _("Save successfully."), 3000);
}

void ui_settings_reset()
{
	strcpy((char*)systemconfig.wifi.ssid, WIFI_SSID);
	lv_textarea_set_text(ui_settings.wifi.ssd, WIFI_SSID);
	
	strcpy((char*)systemconfig.wifi.password, WIFI_PASSWORD);
	lv_textarea_set_text(ui_settings.wifi.pwd, WIFI_PASSWORD);
	
	strcpy((char*)systemconfig.camera.server_ip, CAMERA_SERVER_IP);
	lv_textarea_set_text(ui_settings.camera.ip, CAMERA_SERVER_IP);
	
	systemconfig.camera.stream_port = CAMERA_STREAM_PORT;
	ui_helpers_textarea_set_nmuber(ui_settings.camera.stream_port, CAMERA_STREAM_PORT);
	
	systemconfig.camera.ctrl_port = CAMERA_CTRL_PORT;
	ui_helpers_textarea_set_nmuber(ui_settings.camera.control_port, CAMERA_CTRL_PORT);
	
	systemconfig.camera.status = ui_helpers_get_switch_value(ui_settings.camera.status);
	ui_show_messagebox(MESSAGEBOX_INFO, _("Reset successfully."), 3000);
}

void ui_settings_switch_panel(uint8_t view_id)
{
	if (view_id == UI_SETTINGS_SAVE)
	{
		ui_settings_save();
		return;
	}
	else if (view_id == UI_SETTINGS_RESET)
	{
		ui_settings_reset();
		return;
	}
	else if (ui_settings.selected_view_id == view_id) return;
	ui_settings_show_panel(ui_settings.selected_view_id, false);
	ui_settings_show_panel(view_id, true);
	ui_settings.selected_view_id = view_id;
}

void ui_settings_event_submenu_cb(lv_event_t* evt)
{
	int code = (int)(uint8_t*)lv_event_get_user_data(evt);
	ui_settings_switch_panel(code);
	
}

void ui_settings_update_timer(lv_timer_t* timer) {
	
	if (!lv_obj_is_visible(ui_settings_screen)) return;
	switch (ui_settings.selected_view_id)
	{
	case UI_SETTINGS_WIFI: {
			lv_label_set_text(ui_settings.wifi.ip, (char*)systemconfig.wifi.ip);
			bool status = ui_helpers_get_switch_value(ui_settings.wifi.status); 
			if (status	!= systemconfig.wifi.status)
			{
				ui_helpers_set_switch_value(ui_settings.wifi.status, systemconfig.wifi.status);
			}
			
		}
		break;
	}
}
void ui_settings_switch_event_cb(lv_event_t* e)
{
	lv_obj_t* obj = lv_event_get_target(e);
	bool status = lv_obj_has_state(obj, LV_STATE_CHECKED);
	if (obj == ui_settings.wifi.status)
	{
		if (status) wifi_start();
		else wifi_stop();
	}
}
void ui_settings_wifi_init()
{
	uint8_t x, y;
	lv_obj_t* obj = ui_create_panel(ui_settings_screen, UI_PANEL_BACGROUND_COLOR, false);
	lv_obj_set_pos(obj, 90, 40);
	lv_obj_set_size(obj, SCREEN_WIDTH - 100, SCREEN_HEIGHT - 50);
	ui_settings.wifi.panel = obj;
	
	obj = ui_create_label(ui_settings.wifi.panel, _("WIFI"), &wkgothic_20);
	lv_obj_align(obj, LV_ALIGN_TOP_MID, 0, 10);
	
	x = 20; y = 50;
	obj = ui_create_label(ui_settings.wifi.panel, _("ACTIVE"), &wkgothic_16);
	lv_obj_set_pos(obj, x, y);
	
	obj = lv_switch_create(ui_settings.wifi.panel);
	ui_settings.wifi.status = obj;
	lv_obj_add_event_cb(obj, ui_settings_switch_event_cb, LV_EVENT_VALUE_CHANGED, NULL);
	lv_obj_set_pos(obj, x + 150, y);
	
	y += UI_DEFAULT_BUTTON_HEIGHT + UI_GAP;
	obj = ui_create_label(ui_settings.wifi.panel, _("SSD"), &wkgothic_16);
	lv_obj_set_pos(obj, x, y);
	
	obj = ui_create_textarea(ui_settings.wifi.panel, 150, UI_DEFAULT_BUTTON_HEIGHT, false);
	ui_settings.wifi.ssd = obj;
	lv_textarea_set_text(ui_settings.wifi.ssd, (const char*)systemconfig.wifi.ssid);
	lv_obj_set_pos(obj, x + 150, y);
	
	y += UI_DEFAULT_BUTTON_HEIGHT + UI_GAP;
	obj = ui_create_label(ui_settings.wifi.panel, _("PASSWORD"), &wkgothic_16);
	lv_obj_set_pos(obj, x, y);
	
	obj = ui_create_textarea(ui_settings.wifi.panel, 150, UI_DEFAULT_BUTTON_HEIGHT , false);
	ui_settings.wifi.pwd = obj;
	lv_textarea_set_text(ui_settings.wifi.pwd, (const char*)systemconfig.wifi.password);
	lv_obj_set_pos(obj, x + 150, y);
	
	y += UI_DEFAULT_BUTTON_HEIGHT + UI_GAP;
	obj = ui_create_label(ui_settings.wifi.panel, _("IP:"), &wkgothic_16);
	lv_obj_set_pos(obj, x, y);
	
	obj = ui_create_label(ui_settings.wifi.panel, _("192.168.4.1"), &wkgothic_16);
	ui_settings.wifi.ip = obj;
	lv_obj_set_pos(obj, x+150, y);
	
	ui_settings.selected_view_id = UI_SETTINGS_WIFI;
}

void ui_settings_camera_init()
{
	lv_obj_t* obj = ui_create_panel(ui_settings_screen, UI_PANEL_BACGROUND_COLOR, false);
	lv_obj_set_pos(obj, 90, 40);
	lv_obj_set_size(obj, SCREEN_WIDTH - 100, SCREEN_HEIGHT - 50);
	ui_settings.camera.panel = obj;
	
	int x, y;
	obj = ui_create_label(ui_settings.camera.panel, _("CAMERA"), &wkgothic_20);
	lv_obj_align(obj, LV_ALIGN_TOP_MID, 0, 10);
	
	x = 20; y = 50;
	
	obj = ui_create_label(ui_settings.camera.panel, _("ACTIVE"), &wkgothic_16);
	lv_obj_set_pos(obj, x, y);
	
	obj = lv_switch_create(ui_settings.camera.panel);
	ui_settings.camera.status = obj;
	lv_obj_add_event_cb(obj, ui_settings_switch_event_cb, LV_EVENT_VALUE_CHANGED, NULL);
	lv_obj_set_pos(obj, x + 150, y);
	
	y += UI_DEFAULT_BUTTON_HEIGHT + UI_GAP;
	obj = ui_create_label(ui_settings.camera.panel, _("IP:"), &wkgothic_16);
	lv_obj_set_pos(obj, x, y);
	
	obj = ui_create_textarea(ui_settings.camera.panel, 150, UI_DEFAULT_BUTTON_HEIGHT, false);
	lv_textarea_set_text(obj, (const char*)systemconfig.camera.server_ip);
	ui_settings.camera.ip = obj;
	lv_obj_set_pos(obj, x + 150, y);
	
	y += UI_DEFAULT_BUTTON_HEIGHT + UI_GAP;
	obj = ui_create_label(ui_settings.camera.panel, _("STREAM PORT"), &wkgothic_16);
	lv_obj_set_pos(obj, x, y);
	
	obj = ui_create_textarea(ui_settings.camera.panel, 150, UI_DEFAULT_BUTTON_HEIGHT, false);
	ui_settings.camera.stream_port = obj;
	ui_helpers_textarea_set_nmuber(obj, systemconfig.camera.stream_port);
	lv_obj_set_pos(obj, x + 150, y);
	
	y += UI_DEFAULT_BUTTON_HEIGHT + UI_GAP;
	obj = ui_create_label(ui_settings.camera.panel, _("CTRL PORT"), &wkgothic_16);
	lv_obj_set_pos(obj, x, y);
	
	obj = ui_create_textarea(ui_settings.camera.panel, 150, UI_DEFAULT_BUTTON_HEIGHT, false);
	ui_settings.camera.control_port = obj;
	ui_helpers_textarea_set_nmuber(obj, systemconfig.camera.ctrl_port);
	lv_obj_set_pos(obj, x + 150, y);
	
	lv_obj_add_flag(ui_settings.camera.panel, LV_OBJ_FLAG_HIDDEN);
}

void ui_settings_serial_init()
{
	lv_obj_t* obj = ui_create_panel(ui_settings_screen, UI_PANEL_BACGROUND_COLOR, false);
	lv_obj_set_pos(obj, 90, 40);
	lv_obj_set_size(obj, SCREEN_WIDTH - 100, SCREEN_HEIGHT - 50);
	ui_settings.serial.panel = obj;
	
	lv_obj_add_flag(ui_settings.serial.panel, LV_OBJ_FLAG_HIDDEN);
}

void ui_settings_info_init()
{
	lv_obj_t* obj = ui_create_panel(ui_settings_screen, UI_PANEL_BACGROUND_COLOR, false);
	lv_obj_set_pos(obj, 90, 40);
	lv_obj_set_size(obj, SCREEN_WIDTH - 100, SCREEN_HEIGHT - 50);
	ui_settings.info.panel = obj;
	
	lv_obj_add_flag(ui_settings.info.panel, LV_OBJ_FLAG_HIDDEN);
}

void ui_settings_screen_init(void)
{	
	ui_settings_screen = ui_create_screen();
	uint16_t x = 5, y = 5, gap_x = 5;
	lv_obj_t* obj;
	
	obj = ui_create_button(ui_settings_screen, LV_SYMBOL_LEFT, UI_DEFAULT_BUTTON_HEIGHT, UI_DEFAULT_BUTTON_HEIGHT, 3, &lv_font_montserrat_20, ui_back_event_cb, NULL);
	ui_helpers_button_set_opa(obj, 0);
	ui_helpers_button_color(obj, UI_BUTTON_ACTIVE_BG_COLOR, 0x00ffff);
	lv_obj_set_pos(obj, x+2, y);
	
	y += UI_DEFAULT_BUTTON_HEIGHT + UI_GAP;
	obj = ui_create_button(ui_settings_screen, _("WIFI"), UI_DEFAULT_BUTTON_WIDTH, UI_DEFAULT_BUTTON_HEIGHT, 3, &wkgothic_16, ui_settings_event_submenu_cb, (void*)UI_SETTINGS_WIFI);
	ui_settings.sub_menu_wifi = obj;
	lv_obj_set_pos(obj, x, y);
	
	y += UI_DEFAULT_BUTTON_HEIGHT + UI_GAP;
	obj = ui_create_button(ui_settings_screen, _("CAMERA"), UI_DEFAULT_BUTTON_WIDTH, UI_DEFAULT_BUTTON_HEIGHT, 3, &wkgothic_16, ui_settings_event_submenu_cb, (void*)UI_SETTINGS_CAMERA);
	ui_settings.sub_menu_camera = obj;
	lv_obj_set_pos(obj, x, y);
	
	y += UI_DEFAULT_BUTTON_HEIGHT + UI_GAP;
	obj = ui_create_button(ui_settings_screen, _("SERIAL"), UI_DEFAULT_BUTTON_WIDTH, UI_DEFAULT_BUTTON_HEIGHT, 3, &wkgothic_16, ui_settings_event_submenu_cb, (void*)UI_SETTINGS_SERIAL);
	ui_settings.sub_menu_serial = obj;
	lv_obj_set_pos(obj, x, y);
	
	y += UI_DEFAULT_BUTTON_HEIGHT + UI_GAP;
	obj = ui_create_button(ui_settings_screen, _("INFO"), UI_DEFAULT_BUTTON_WIDTH, UI_DEFAULT_BUTTON_HEIGHT, 3, &wkgothic_16, ui_settings_event_submenu_cb, (void*)UI_SETTINGS_INFO);
	ui_settings.sub_menu_info = obj;
	lv_obj_set_pos(obj, x, y);
	
	y = SCREEN_HEIGHT - (UI_DEFAULT_BUTTON_HEIGHT + UI_GAP);
	obj = ui_create_button(ui_settings_screen, _("RESET"), UI_DEFAULT_BUTTON_WIDTH, UI_DEFAULT_BUTTON_HEIGHT, 3, &wkgothic_16, ui_settings_event_submenu_cb, (void*)UI_SETTINGS_RESET);
	lv_obj_set_pos(obj, x, y);
	
	y -= UI_DEFAULT_BUTTON_HEIGHT + UI_GAP;
	obj = ui_create_button(ui_settings_screen, _("SAVE"), UI_DEFAULT_BUTTON_WIDTH, UI_DEFAULT_BUTTON_HEIGHT, 3, &wkgothic_16, ui_settings_event_submenu_cb, (void*)UI_SETTINGS_SAVE);
	lv_obj_set_pos(obj, x, y);
	
	ui_settings_wifi_init();
	ui_settings_camera_init();
	ui_settings_serial_init();
	ui_settings_info_init();
	ui_settings_switch_panel(UI_SETTINGS_WIFI);
	lv_timer_create(ui_settings_update_timer, 1000, NULL);
}