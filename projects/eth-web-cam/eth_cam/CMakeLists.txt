if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    include(FetchContent)
    FetchContent_Declare(waveshare_eth_cam
        URL https://files.waveshare.com/wiki/ESP32-S3-ETH/ESP32-S3-ETH-Demo.zip
        URL_HASH SHA256=1c7c1031df3a6912cf8544d0f89f02ebaf9fb068ee005413c68cb414a437075c
        PATCH_COMMAND git apply --no-index --whitespace=nowarn "${CMAKE_CURRENT_LIST_DIR}/esphub.patch")
    FetchContent_GetProperties(waveshare_eth_cam)
    if(NOT waveshare_eth_cam_POPULATED)
        FetchContent_Populate(waveshare_eth_cam)
    endif()

    set(examples "${waveshare_eth_cam_SOURCE_DIR}/ESP-IDF/example")
    set(demo "${examples}/13_ETH_Web_CAM/main")
    set(cam "${examples}/cam_web_common")
    set(eth "${examples}/eth_w5500_common")
    set(sources "${demo}/eth_web_cam.c" "${demo}/web_page.c"
                "${cam}/cam_web.c" "${eth}/w5500_board.c")
    set(includes "${cam}/include" "${eth}/include")
    set_source_files_properties("${demo}/eth_web_cam.c" PROPERTIES
        COMPILE_DEFINITIONS "app_main=waveshare_eth_web_cam_main")
endif()

idf_component_register(SRCS ${sources}
    PRIV_INCLUDE_DIRS ${includes}
    PRIV_REQUIRES eh_agent esp_event esp_http_server esp_eth esp_netif esp_driver_gpio
                  esp_driver_spi esp_hw_support esp32-camera)
