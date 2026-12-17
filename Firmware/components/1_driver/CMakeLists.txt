idf_component_register(SRCS "drv_bus.c" "drv_tca9554.c" "drv_st7796.c" "drv_ft6336.c" "drv_pcf85063.c"
                            "drv_axp2101.c" "drv_es8311.c" "drv_bus.c" "drv_backlight.c"
                       INCLUDE_DIRS "include"
                       REQUIRES 0_hal board esp_lcd)
