if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    include(FetchContent)
    FetchContent_Declare(waveshare_upstream_wifi_web
        URL https://codeload.github.com/waveshareteam/ESP32-S3-RS485-WLED/tar.gz/2e7d5977dd2eea6ff3360fc6627d81564d88b066
        URL_HASH SHA256=f9de26a8b2fb7dcceb0717a81888a3bb1caf313a5e3292d6480e8d741f9af685
        PATCH_COMMAND git apply --no-index --whitespace=nowarn "${CMAKE_CURRENT_LIST_DIR}/esphub.patch")
    FetchContent_GetProperties(waveshare_upstream_wifi_web)
    if(NOT waveshare_upstream_wifi_web_POPULATED)
        FetchContent_Populate(waveshare_upstream_wifi_web)
    endif()

    set(demo "${waveshare_upstream_wifi_web_SOURCE_DIR}/Example/ESP-IDF-6.0.2/04_Main_wifi_ap")
    set(sources "${demo}/main/main.c" "${EH_PROJECT_DIR}/../../common/apsta/esphub_apsta.c")
    set(includes "${EH_PROJECT_DIR}/../../common/apsta")
    foreach(component button_service rs485_service light_service wifi_web audio_service i2c speaker_microphone)
        set(dir "${demo}/components/${component}")
        file(GLOB component_sources "${dir}/*.c")
        list(APPEND sources ${component_sources})
        list(APPEND includes "${dir}")
    endforeach()
    set_source_files_properties("${demo}/main/main.c" PROPERTIES COMPILE_DEFINITIONS "app_main=waveshare_demo_main")

endif()

idf_component_register(
    SRCS ${sources}
    PRIV_INCLUDE_DIRS ${includes}
    EMBED_TXTFILES ${embed_files}
    PRIV_REQUIRES eh_agent esp_event esp_http_server esp_netif esp_timer esp_wifi lwip
        driver esp_driver_gpio esp_driver_i2c esp_driver_i2s esp_driver_rmt esp_driver_uart
        espressif__esp_codec_dev espressif__i2c_bus
)
