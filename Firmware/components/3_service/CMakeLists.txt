idf_component_register(SRCS "svc_settings.c" "svc_display.c" "svc_time.c" "svc_wifi.c"
                            "svc_ble.c" "svc_link.c" "svc_audio.c" "svc_power.c" "svc_console.c" "svc_ota.c"
                       INCLUDE_DIRS "include"
                       REQUIRES 1_driver board 2_protocol lvgl__lvgl
                       PRIV_REQUIRES nvs_flash esp_wifi esp_netif esp_event wifi_provisioning bt
                                     esp_timer lwip esp_driver_usb_serial_jtag vfs app_update mbedtls)
