/*
 * SPDX-FileCopyrightText: 2010-2022 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include "main.h"
#include "storage/nvs.h"
#include "wifi/wifi.h"
#include "ui/ui.h"

const char *TAG = "SONGASOFT";
bool IsInitialized = false;
SYSTEMCONFIG systemconfig;

extern "C" void app_main(void)
{
  esp_err_t ret = nvs_flash_init();
  if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
  {
      ESP_ERROR_CHECK(nvs_flash_erase());
      ret = nvs_flash_init();
  }
  bsp_display_cfg_t cfg = {
    .lvgl_port_cfg = ESP_LVGL_PORT_INIT_CONFIG(),
    .buffer_size = EXAMPLE_LCD_QSPI_H_RES * EXAMPLE_LCD_QSPI_V_RES,
    .rotate = LV_DISP_ROT_90,
  };

  bsp_display_start_with_config(&cfg);
  bsp_display_backlight_on();

  bsp_display_lock(0);

  storage_nvs_init();

  InitUI();
  // lv_demo_widgets();
  bsp_display_unlock();
}


bool load_configuration()
{
	storage_nvs_get_blob(NVS_KEY_CONFIG, &systemconfig);
	
	if (!strlen((const char*)systemconfig.wifi.ssid)) strcpy((char*)systemconfig.wifi.ssid, WIFI_SSID);
	if (!strlen((const char*)systemconfig.wifi.password)) strcpy((char*)systemconfig.wifi.password, WIFI_PASSWORD);
	
	if (!strlen((const char*)systemconfig.camera.server_ip)) strcpy((char*)systemconfig.camera.server_ip, CAMERA_SERVER_IP);
	
	if (!systemconfig.camera.stream_port) systemconfig.camera.stream_port = CAMERA_STREAM_PORT;
	if (!systemconfig.camera.ctrl_port) systemconfig.camera.ctrl_port = CAMERA_CTRL_PORT;
	
	return true;
}
bool save_configuration()
{
	systemconfig.initialized = 1;
	return storage_nvs_set_blob(NVS_KEY_CONFIG, &systemconfig, sizeof(SYSTEMCONFIG));
	//return storage_partition_write(STORAGE_ADDRESS_SETTINGS, &systemconfig, sizeof(SYSTEMCONFIG));
}
