// CaddxIPGateway.cpp
// Initialization and main loop

#include <Arduino.h>
#include "NX584Message.h"
#include "Config.h"
#include "MQTT.h"
#include "DCUI.h"
#include "NX584.h"
#include "DL900.h"
#include "NXPanel.h"
#include "NXPanelStateItem.h"
#include "WebUI.h"
#include "FailSafeOTA.h"
#include <esp_task_wdt.h>

#if ETH_ENABLED == 1
#include <ETH.h>
#endif


#define LOG_TAG "MAIN"

extern NXPanel panel;

bool otaPendingVerify = false;
uint32_t boot_time = 0;

#if USE_OTA_ROLLBACK
extern "C" bool verifyRollbackLater() {
  return true;
}
#endif

void setup() {

	Serial.begin(19200);
    Serial.setDebugOutput(true);
    Serial.println("Booting...");
    esp_log_level_set("*", ESP_LOG_INFO);

    esp_task_wdt_config_t wdt_config = {
        .timeout_ms = WDT_TIMEOUT,
        .idle_core_mask = (1 << CONFIG_FREERTOS_NUMBER_OF_CORES) - 1,
        .trigger_panic = true
    };
    if (esp_task_wdt_reconfigure(&wdt_config) != ESP_OK) {
        esp_task_wdt_init(&wdt_config);
    }
    esp_task_wdt_add(NULL);

    otaPendingVerify = FailSafeOTA::needsVerification();
    boot_time = millis();

#if ETH_ENABLED == 1
    ETH.begin();
#endif

    gpio_reset_pin(CFGCLR_PIN);
    gpio_set_direction(CFGCLR_PIN, GPIO_MODE_INPUT);
    gpio_pullup_en(CFGCLR_PIN);
    gpio_pulldown_dis(CFGCLR_PIN);


    if (gpio_get_level(CFGCLR_PIN) == 0) {
        ESP_LOGI(LOG_TAG, "Config reset to defaults");
        WebUI::cfgDelete();
    }

    WebUI::start();
    Config.load();

#if ETH_ENABLED == 1
    ETH.config(Config.ip, Config.gateway, Config.subnet, Config.dns);
    ESP_LOGI(LOG_TAG, "Server started on %s/%s, default gateway on %s, DNS server %s", Config.ip.toString().c_str(), Config.subnet.toString().c_str(), Config.gateway.toString().c_str(), Config.dns.toString().c_str());
#endif 

    if (!Config.password.isEmpty())
        ESP_LOGW(LOG_TAG, "WebUI password: %s", Config.password.c_str());

    FailSafeOTA::setupOTA(); 

    panel.start(Config.busAddress);

    // Debug, DCUI and other features are started from WebUI::onVarChange() on CRMui3 initialization


    if (!Config.mqttServer.isEmpty()) {
        MQTT.start(Config.mqttServer, Config.mqttUsername, Config.mqttPassword);
        ESP_LOGI(LOG_TAG, "MQTT broker is set to %s with username %s", Config.mqttServer.c_str(), Config.mqttUsername.c_str());
    } else
        ESP_LOGI(LOG_TAG, "MQTT disabled");

}

void loop() {
    static uint32_t last_stat_update = 0;
    static uint32_t last_full_update = 0;
    esp_task_wdt_reset();
    if (millis() - boot_time > OTA_VERIFICATION_TIMEOUT && otaPendingVerify) {
        FailSafeOTA::makeVerification();
        otaPendingVerify = false;
    }
    if (millis() - last_stat_update > WEBUI_UPD_PERIOD_STAT) {
        last_stat_update = millis();
        WebUI::updateStat();
    }
    if (millis() - last_full_update > WEBUI_UPD_PERIOD_FULL) {
        last_full_update = millis();
        WebUI::updateFull();
    }
    WebUI::crmLoop(NULL);
    vTaskDelay(1 / portTICK_PERIOD_MS);
}