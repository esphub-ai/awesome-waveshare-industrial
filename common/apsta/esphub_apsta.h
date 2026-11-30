#pragma once

#include "esp_err.h"
#include "esp_http_server.h"

// Call after esp_wifi_init() and before setting the AP config or starting Wi-Fi.
esp_err_t esphub_prepare_uplink(void);

// Keep the upstream control pages reachable through the SoftAP address.
esp_err_t esphub_ap_clients_only(httpd_handle_t server, int socket_fd);
