#include "Config.h"
#include "WebUI.h"

void Config_t::load()
{
	Config.busAddress = WebUI::configKeyLoad("c_busaddr").toInt();
	Config.ip.fromString(WebUI::configKeyLoad("c_ip"));
	Config.gateway.fromString(WebUI::configKeyLoad("c_gateway"));
	Config.subnet.fromString(WebUI::configKeyLoad("c_subnet"));
	Config.dns.fromString(WebUI::configKeyLoad("c_dns"));
	Config.mqttServer = WebUI::configKeyLoad("c_mqttserver");
	Config.mqttUsername = WebUI::configKeyLoad("c_mqttuser");
	Config.mqttPassword = WebUI::configKeyLoad("c_mqttpassword");
	Config.mqttID = WebUI::configKeyLoad("c_mqttid");
	Config.dl900Enabled = (WebUI::configKeyLoad("c_dl900") == "1");
	Config.nx584Enabled = (WebUI::configKeyLoad("c_nx584") == "1");
	Config.dcuiEnabled = (WebUI::configKeyLoad("c_dcui") == "1");
	Config.dbgEnabled = (WebUI::configKeyLoad("c_dbg") == "1");
	Config.password = WebUI::configKeyLoad("c_password");
}

Config_t Config;