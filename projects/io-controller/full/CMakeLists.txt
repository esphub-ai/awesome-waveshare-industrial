if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    set(src "${waveshare_io_SOURCE_DIR}/apps/full/main")
    set(sources "${src}/main.c" "${src}/app_mqtt.c" "${src}/web_server.c")
    set_source_files_properties("${src}/main.c" PROPERTIES
        COMPILE_DEFINITIONS "app_main=waveshare_io_main")
endif()

idf_component_register(SRCS ${sources}
    PRIV_INCLUDE_DIRS ${src}
    PRIV_REQUIRES eh_agent esp32-wifi-bootstrap nvs_flash spiffs esp_http_server
                  esp_netif can esp_wifi esp_coex board modbus scripting lwip
                  esp_app_format mqtt mbedtls)

if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    set(www "${waveshare_io_SOURCE_DIR}/www")
    set(compressed)
    foreach(file index.html qrcode.min.js codemirror.min.js codemirror.min.css codemirror-javascript.min.js)
        add_custom_command(OUTPUT "${www}/${file}.gz"
            COMMAND gzip -9 -n -k -f "${www}/${file}"
            DEPENDS "${www}/${file}" VERBATIM)
        list(APPEND compressed "${www}/${file}.gz")
    endforeach()
    add_custom_target(waveshare_io_www DEPENDS ${compressed})
    spiffs_create_partition_image(storage "${www}" FLASH_IN_PROJECT DEPENDS waveshare_io_www)
endif()
