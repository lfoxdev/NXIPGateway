// Config.h
// Constants and runtime configuration

#pragma once

#include <IPAddress.h>
#include <WString.h>

#define VERSION "1.1.1U4"

// Panel address on NX bus
#define PANEL 0x08

// Zone and partition count
#define MAX_PARTITION 8
#define MAX_ZONE 48

// Maximum raw NX message length, bytes
#define MAX_PACKET_SIZE 25

// NX bus queue length
#define NX_MSG_QUEUE_LEN 30
#define NX_DBG_QUEUE_LEN 20

// How long to wait for free space in send queue
#define REQUEST_TOUT_MS 1000
// How long to wait for panel response
#define RESPONSE_TOUT_MS 1000

// How many retries would be done if panel not answers
#define RQ_RETRIES 3

// How often quick stats (serial, time...) would be updated on web page
#define WEBUI_UPD_PERIOD_STAT 1000
// How often full panel status would be updated on web page
#define WEBUI_UPD_PERIOD_FULL 10000

// Watchdog timer, ms
#define WDT_TIMEOUT 60000

// Firware will check IPv4 gateway reachability after OTA and roll back firmware if gateway is inaccessibble
#define USE_OTA_ROLLBACK true
// How many seconds to wait for connecting to the network before rolling back the firmware 
#define OTA_VERIFICATION_TIMEOUT 15000

// TCP ports
#define DIRECT_UI_PORT 23
#define NX584_PORT 1584
#define DL900_PORT 9998
#define DEBUG_PORT 3333

// NX bus serial configuration
#define RX_PIN          GPIO_NUM_14  
#define TX_PIN          GPIO_NUM_15  
// #define DBG_PIN         GPIO_NUM_2	// If defined would strob on each serial I/O interrupt - connect logic analyzer here
#define INVERSE_RX      false
#define INVERSE_TX      true

// Pull this pin down on boot to reset configuration to default
#define CFGCLR_PIN		GPIO_NUM_4

// Turn this to true if panel sends unknown messages or messages with length different from defined in NXMessage.h
#define DISABLE_MSG_END_DETECTION_BY_LEN	false


// Dafault configuration
#define DEFAULT_BUS_ADDRESS	"79"
#define DEFAULT_IP			"192.168.1.200"
#define DEFAULT_MASK		"255.255.255.0"
#define DEFAULT_GATEWAY		"192.168.1.1"
#define DEFAULT_DNS			"192.168.1.1"
#define DEFAULT_MQTT_SRV	"mqtt://example.com"
#define DEFAULT_MQTT_USER	""
#define DEFAULT_MQTT_PASS	""
#define DEFAULT_MQTT_ID		("nxipgw/" + WebUI::getID())
#define DEFAULT_PASSWORD	"caddx"

class Config_t {
public:
	uint8_t busAddress;
	IPAddress ip;
	IPAddress gateway;
	IPAddress subnet;
	IPAddress dns;
	String mqttServer;
	String mqttUsername;
	String mqttPassword;
	String mqttID;
	bool nx584Enabled;
	bool dl900Enabled;
	bool dcuiEnabled;
	bool dbgEnabled;
	String password;
	void load();
};

extern Config_t Config;
