idf_component_register(SRCS "hal_i2c.c" "hal_pwm.c" "hal_lcd_bus.c" "hal_i2s.c"
                       INCLUDE_DIRS "include"
                       REQUIRES esp_driver_i2c esp_driver_ledc esp_driver_spi esp_driver_i2s esp_lcd)
