#pragma once
#include <stdio.h>
#include <inttypes.h>
#include <string.h>
#include "sdkconfig.h"
#include "nvs_flash.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "display.h"
#include "esp_bsp.h"
#include "lv_port.h"
#include <esp_log.h>
#include <esp_flash.h>
#include <esp_event.h>
#include <esp_chip_info.h>
#include <esp_system.h>
#include <esp_heap_caps.h>
#include <soc/rtc.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>
#include "freertos/task.h"
#include "freertos/event_groups.h"
#include "configure.h"

extern const char *TAG;
extern SYSTEMCONFIG systemconfig;
extern bool IsInitialized;
extern char temp_string[256];
bool load_configuration();
bool save_configuration();