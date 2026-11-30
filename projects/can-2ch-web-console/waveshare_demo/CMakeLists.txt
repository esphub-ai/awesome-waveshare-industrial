if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    include(FetchContent)
    FetchContent_Declare(waveshare_upstream_esp_bsp
        URL https://codeload.github.com/waveshareteam/ESP32-S3-CAN-2CH/tar.gz/ef21625d65c2febf46667c9fa6d3f2b57ef5f7ce
        URL_HASH SHA256=656b352ccf33176e9d734c5922af4ae499f41bab489c3994bafa8d0b49b97e23
        PATCH_COMMAND git apply --no-index --whitespace=nowarn "${CMAKE_CURRENT_LIST_DIR}/esphub.patch")
    FetchContent_GetProperties(waveshare_upstream_esp_bsp)
    if(NOT waveshare_upstream_esp_bsp_POPULATED)
        FetchContent_Populate(waveshare_upstream_esp_bsp)
    endif()

    set(demo "${waveshare_upstream_esp_bsp_SOURCE_DIR}/examples/ESP-IDF-v5.5.2/01_WIFI_AP")
    set(sources "${demo}/main/main.c" "${EH_PROJECT_DIR}/../../common/apsta/esphub_apsta.c")
    set(includes "${EH_PROJECT_DIR}/../../common/apsta")
    foreach(component esp_bsp)
        set(dir "${demo}/components/${component}")
        file(GLOB component_sources "${dir}/*.c")
        list(APPEND sources ${component_sources})
        list(APPEND includes "${dir}")
    endforeach()
    set_source_files_properties("${demo}/main/main.c" PROPERTIES COMPILE_DEFINITIONS "app_main=waveshare_demo_main")
    set(embed_files "${demo}/components/esp_bsp/root.html" "${demo}/components/esp_bsp/rtc.html")
endif()

idf_component_register(
    SRCS ${sources}
    PRIV_INCLUDE_DIRS ${includes}
    EMBED_TXTFILES ${embed_files}
    PRIV_REQUIRES eh_agent esp_event esp_http_server esp_netif esp_timer esp_wifi lwip
        driver esp_driver_gpio esp_driver_i2c esp_driver_spi esp_driver_twai
)
