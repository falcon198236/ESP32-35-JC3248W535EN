# This file was automatically generated for projects
# without default 'CMakeLists.txt' file.

idf_component_register(SRCS 
                        "esp_bsp.c"
                        "esp_lcd_axs15231b.c"
                        "esp_lcd_touch.c"
                        "lv_port.c"
                    INCLUDE_DIRS "."
                    REQUIRES "esp_lcd" "driver" "lvgl")
