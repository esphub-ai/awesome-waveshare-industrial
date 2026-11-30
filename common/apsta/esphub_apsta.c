#include "esphub_apsta.h"

#include <string.h>

#include "eh_agent.h"
#include "esp_check.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_timer.h"
#include "esp_wifi.h"
#include "lwip/sockets.h"

static const char *TAG = "esphub_apsta";
static eh_wifi_config_t networks[EH_WIFI_MAX];
static esp_timer_handle_t retry_timer;
static int network_count;
static int network_index;

static void connect_saved_network(void)
{
    const eh_wifi_config_t *network = &networks[network_index];
    wifi_config_t config = {
        .sta.scan_method = WIFI_ALL_CHANNEL_SCAN,
        .sta.sort_method = WIFI_CONNECT_AP_BY_SIGNAL,
    };
    memcpy(config.sta.ssid, network->ssid, strnlen(network->ssid, sizeof(config.sta.ssid)));
    memcpy(config.sta.password, network->password, strnlen(network->password, sizeof(config.sta.password)));
    config.sta.threshold.authmode = network->password[0] ? WIFI_AUTH_WPA_PSK : WIFI_AUTH_OPEN;
    esp_err_t error = esp_wifi_set_config(WIFI_IF_STA, &config);
    memset(&config, 0, sizeof(config));
    if (error == ESP_OK) {
        error = esp_wifi_connect();
    }
    if (error != ESP_OK) {
        ESP_LOGW(TAG, "Station connection could not start: %s", esp_err_to_name(error));
        (void)esp_timer_start_once(retry_timer, 15000000);
    }
}

static void retry_saved_network(void *arg)
{
    (void)arg;
    connect_saved_network();
}

static void station_event(void *arg, esp_event_base_t event, int32_t id, void *data)
{
    (void)arg;
    (void)event;
    (void)data;
    if (id == WIFI_EVENT_STA_START) {
        connect_saved_network();
    } else if (id == WIFI_EVENT_STA_DISCONNECTED) {
        network_index = (network_index + 1) % network_count;
        if (network_index == 0) {
            (void)esp_timer_start_once(retry_timer, 15000000);
        } else {
            connect_saved_network();
        }
    }
}

esp_err_t esphub_prepare_uplink(void)
{
    ESP_RETURN_ON_ERROR(esp_wifi_set_storage(WIFI_STORAGE_RAM), TAG, "set Wi-Fi storage");
    network_count = eh_wifi_list(networks, EH_WIFI_MAX);
    if (network_count <= 0) {
        return esp_wifi_set_mode(WIFI_MODE_AP);
    }

    ESP_RETURN_ON_FALSE(esp_netif_create_default_wifi_sta(), ESP_ERR_NO_MEM, TAG, "create STA netif");
    const esp_timer_create_args_t timer = {
        .callback = retry_saved_network,
        .name = "uplink_retry",
    };
    ESP_RETURN_ON_ERROR(esp_timer_create(&timer, &retry_timer), TAG, "create STA retry timer");
    ESP_RETURN_ON_ERROR(esp_event_handler_register(WIFI_EVENT, WIFI_EVENT_STA_START, station_event, NULL),
                        TAG, "register station start");
    ESP_RETURN_ON_ERROR(esp_event_handler_register(WIFI_EVENT, WIFI_EVENT_STA_DISCONNECTED, station_event, NULL),
                        TAG, "register station disconnect");
    return esp_wifi_set_mode(WIFI_MODE_APSTA);
}

esp_err_t esphub_ap_clients_only(httpd_handle_t server, int socket_fd)
{
    (void)server;
    struct sockaddr_storage local_address;
    socklen_t size = sizeof(local_address);
    if (getsockname(socket_fd, (struct sockaddr *)&local_address, &size) != 0 ||
        local_address.ss_family != AF_INET) {
        return ESP_FAIL;
    }
    const struct sockaddr_in *local_ipv4 = (const struct sockaddr_in *)&local_address;
    return local_ipv4->sin_addr.s_addr == ESP_IP4TOADDR(192, 168, 4, 1) ? ESP_OK : ESP_FAIL;
}
