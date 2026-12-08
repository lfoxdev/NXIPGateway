#pragma once

#include <Arduino.h>
#include <esp_ota_ops.h>
#include <ESP32Ping.h>
#include <esp_log.h>

#define LOG_TAG "OTA"

namespace FailSafeOTA {

    uint32_t last_ota_time = 0;

    void setupOTA() {
        ArduinoOTA
        .onStart([]() {
        panel.stop();
        if (ArduinoOTA.getCommand() == U_FLASH) {
            WebUI::notify("orange", F("Start updating firmware"));
            ESP_LOGI(LOG_TAG, "Start updating firmware");
        }
        else {
            WebUI::notify("orange", F("Start updating filesystem"));
            ESP_LOGI(LOG_TAG, "Start updating filesystem");
        }
        })
        .onEnd([]() {
            WebUI::notify("orange", F("Update complete. Rebooting..."));
            ESP_LOGI(LOG_TAG, "Update complete. Rebooting...");
            })
        .onProgress([](unsigned int progress, unsigned int total) {
        if (millis() - last_ota_time > 500) {
            WebUI::notify("orange", "Updating " + String(progress / (total / 100)) + "%");
            ESP_LOGI(LOG_TAG, "Progress: %u%%", (progress / (total / 100)));
            last_ota_time = millis();
        }
            })
        .onError([](ota_error_t error) {
        ESP_LOGE(LOG_TAG, "Error[%u]: ", error);
        if (error == OTA_AUTH_ERROR) {
            WebUI::notify("orange", F("Update error: Auth Failed"));
            ESP_LOGE(LOG_TAG, "Auth Failed");
        }
        else if (error == OTA_BEGIN_ERROR) {
            WebUI::notify("orange", F("Update error: Begin Failed"));
            ESP_LOGE(LOG_TAG, "Begin Failed");
        }
        else if (error == OTA_CONNECT_ERROR) {
            WebUI::notify("orange", F("Update error: Connect Failed"));
            ESP_LOGE(LOG_TAG, "Connect Failed");
        }
        else if (error == OTA_RECEIVE_ERROR) {
            WebUI::notify("orange", F("Update error: Receive Failed"));
            ESP_LOGE(LOG_TAG, "Receive Failed");
        }
        else if (error == OTA_END_ERROR) {
            WebUI::notify("orange", F("Update error: End Failed"));
            ESP_LOGE(LOG_TAG, "End Failed");
        }
            });

        ArduinoOTA.setHostname(Config.mqttID.c_str());
        ArduinoOTA.setPassword(Config.password.c_str());
        ArduinoOTA.begin();

        esp_timer_create_args_t ota_timer_args = {
            .callback = [](void*){
            ArduinoOTA.handle();
            },
            .arg = nullptr,
            .dispatch_method = ESP_TIMER_TASK,
            .name = "ota_timer"
        };
        esp_timer_handle_t ota_timer;
        esp_timer_create(&ota_timer_args, &ota_timer);
        esp_timer_start_periodic(ota_timer, 100000);
    }

    bool needsVerification() {
#if USE_OTA_ROLLBACK
        const esp_partition_t *running = esp_ota_get_running_partition();
        esp_ota_img_states_t state;
        if (esp_ota_get_state_partition(running, &state) != ESP_OK) {
        ESP_LOGI(LOG_TAG, "OTA is not used");
        return false;
        }
        else if (state == ESP_OTA_IMG_PENDING_VERIFY) {
            ESP_LOGI(LOG_TAG, "Firmware is pending verification!");
            return true;
        }
        else {
            ESP_LOGI(LOG_TAG, "Firmware state %d", state);
            return false;
        }
#elif
        ESP_LOGI(LOG_TAG, "Firmware verification disabled");
        return false;
#endif
    }

    void makeVerification() {
#if USE_OTA_ROLLBACK
        ESP_LOGI(LOG_TAG, "Firmware verification started");
        bool selfTestPassed = false;
        esp_netif_t *netif = NULL;
        esp_netif_ip_info_t ip_info;
        while ((netif = esp_netif_next_unsafe(netif)) != NULL) {
            if (esp_netif_is_netif_up(netif) && esp_netif_get_ip_info(netif, &ip_info) == ESP_OK && ip_info.gw.addr != 0) {
                bool ping_result = Ping.ping(ip_info.gw.addr, 4);
                ESP_LOGI(LOG_TAG, "Pinging gateway %s - %s", IPAddress(ip_info.gw.addr).toString().c_str(), ping_result ? "successful" : "unsuccessful");
                selfTestPassed = selfTestPassed || ping_result;
            }
            if (selfTestPassed)
                break;
            vTaskDelay (100 / portTICK_RATE_MS);
        }
        if (selfTestPassed) {
            ESP_LOGI(LOG_TAG, "Self-test passed, confirming new firmware.");
            esp_ota_mark_app_valid_cancel_rollback();
        } else {
            ESP_LOGE(LOG_TAG, "Self-test failed, rolling back...");
            Serial.flush();
            esp_ota_mark_app_invalid_rollback_and_reboot();
        }
#endif
    }
}