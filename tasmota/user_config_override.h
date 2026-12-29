/*
  user_config_override.h - Unified TH3D EZHome configuration for Tasmota v16.1.0

  Supported build flags (selected via platformio_override.ini):
    - EZPLUG_V1_BUILD       (ESP8266 - TH3D EZPlug V1)
    - EZPLUG_PLUS_V1_BUILD  (ESP8266 - TH3D EZPlug+ V1 with BL0937 power monitoring)
    - EZBULB_V1_BUILD       (ESP8266 - TH3D EZBulb V1 RGBW bulb)
    - EZHOME_MINIMAL_BUILD  (ESP8266 - Shared HTTPS-capable minimal OTA fallback)
    - EZPLUG_V2_BUILD       (ESP32-C3 - TH3D EZPlug V2 with BL0937 power monitoring)
*/

#ifndef _USER_CONFIG_OVERRIDE_H_
#define _USER_CONFIG_OVERRIDE_H_

// -- EZHome Firmware Version ---------------------
#ifndef EZHOME_VERSION
#define EZHOME_VERSION "5.0.0-beta2"
#endif

// -- Rock-Solid Wi-Fi Defaults (all products) ----
#define EZHOME_WIFI_OUTPUT_POWER     200               // 20.0 dBm (ESP8266: 20.0 dBm; ESP32-C3: unlocks 19.5 dBm max step)
#undef WIFI_NO_SLEEP
#define WIFI_NO_SLEEP                true              // [SetOption127] Keep Wi-Fi radio awake (WIFI_NONE_SLEEP)
#undef WIFI_ARP_INTERVAL
#define WIFI_ARP_INTERVAL            30                // [SetOption41] Gratuitous ARP keepalive every 30s
#undef WIFI_SCAN_AT_RESTART
#define WIFI_SCAN_AT_RESTART         true              // [SetOption56] Scan and connect to strongest AP at boot
#undef WIFI_SCAN_REGULARLY
#define WIFI_SCAN_REGULARLY          true              // [SetOption57] Rescan every 44 min for stronger AP
#undef WIFI_MAX_RETRY_RESTART
#define WIFI_MAX_RETRY_RESTART       20                // Self-heal reboot after ~4-5 min if Wi-Fi stack wedges

// -- Common EZHome Defaults (all products) -------
#undef GUI_SHOW_HOSTNAME
#define GUI_SHOW_HOSTNAME            true              // [SetOption53] Show hostname and IP address in GUI main menu

#undef COLOR_TITLE_TEXT
#define COLOR_TITLE_TEXT             "#82cbe1"         // [WebColor19] Title text color - TH3D Blue

#undef MY_LANGUAGE
#define MY_LANGUAGE                  en_GB             // English (default)

#undef USE_DOMOTICZ                                    // Disable Domoticz

#ifndef EZHOME_MINIMAL_BUILD
  #undef USE_HOME_ASSISTANT
  #define USE_HOME_ASSISTANT                           // Enable Home Assistant Discovery Support
  #undef HOME_ASSISTANT_DISCOVERY_PREFIX
  #define HOME_ASSISTANT_DISCOVERY_PREFIX "homeassistant"
  #undef HOME_ASSISTANT_LWT_TOPIC
  #define HOME_ASSISTANT_LWT_TOPIC   "homeassistant/status"
  #undef HOME_ASSISTANT_LWT_SUBSCRIBE
  #define HOME_ASSISTANT_LWT_SUBSCRIBE true

  #undef USE_TASMOTA_DISCOVERY
  #define USE_TASMOTA_DISCOVERY                        // Enable native Home Assistant Tasmota Discovery

  #undef USE_DISCOVERY
  #define USE_DISCOVERY                                // Enable mDNS webserver advertisement
  #ifndef WEBSERVER_ADVERTISE
    #define WEBSERVER_ADVERTISE                        // Provide access via <Hostname>.local/
  #endif
  #undef MQTT_HOST_DISCOVERY                           // Disabled (causes blocking 3000ms pauses)
#endif

// -- ESP8266 Common EZHome Settings --------------
#if defined(EZPLUG_V1_BUILD) || defined(EZPLUG_PLUS_V1_BUILD) || defined(EZBULB_V1_BUILD) || defined(EZHOME_MINIMAL_BUILD)
  #undef APP_POWERON_STATE
  #define APP_POWERON_STATE          POWER_ALL_ON      // [PowerOnState] Power On Relay state

  // Enable BearSSL TLS (with ECDSA for github.com, without SHA384 to save flash) for direct GitHub Releases HTTPS OTA
  #ifndef USE_TLS
    #define USE_TLS
  #endif
  #ifndef USE_MQTT_TLS_ECDSA
    #define USE_MQTT_TLS_ECDSA                         // Required for github.com ECDSA certificate
  #endif
  #undef USE_MQTT_TLS_SHA384                           // Not needed for insecure HTTPS OTA (saves ~5.5k flash)
  #ifndef USE_EZHOME_ESP8266_HTTPS_OTA
    #define USE_EZHOME_ESP8266_HTTPS_OTA
  #endif

  // Strip unused drivers to keep firmware small and maximize free DRAM for BearSSL HTTPS OTA
  #undef USE_IMPROV
  #undef USE_EMULATION_HUE
  #undef USE_EMULATION_WEMO
  #undef USE_EMULATION_SHELLY
  #undef USE_TIMERS
  #undef USE_TIMERS_WEB
  #undef USE_SUNRISE
  #undef USE_LOCATION
  #undef USE_UNISHOX_COMPRESSION
  #undef USE_RULES
  #undef SUPPORT_MQTT_EVENT
  #undef USE_SCRIPT
  #undef USE_GPIO_VIEWER

  #undef ROTARY_V1
  #undef USE_SONOFF_RF
  #undef USE_RF_FLASH
  #undef USE_SONOFF_SC
  #undef USE_TUYA_MCU
  #undef USE_TUYA_TIME
  #undef USE_ARMTRONIX_DIMMERS
  #undef USE_PS_16_DZ
  #undef USE_SONOFF_IFAN
  #undef USE_BUZZER
  #undef USE_ARILUX_RF
  #undef USE_SHUTTER
  #undef USE_DEEPSLEEP
  #undef USE_EXS_DIMMER
  #undef USE_PWM_DIMMER
  #undef USE_PWM_DIMMER_REMOTE
  #undef USE_SONOFF_D1
  #undef USE_SHELLY_DIMMER
  #undef USE_DEVICE_GROUPS
  #undef USE_DEVICE_GROUPS_SEND

  #undef USE_LIGHT
  #undef USE_WS2812
  #undef USE_MY92X1
  #undef USE_SM16716
  #undef USE_SM2135
  #undef USE_SM2335
  #undef USE_BP1658CJ
  #undef USE_BP5758D
  #undef USE_SONOFF_L1
  #undef USE_ELECTRIQ_MOODL
  #undef USE_LIGHT_PALETTE
  #undef USE_LIGHT_VIRTUAL_CT
  #undef USE_DGR_LIGHT_SEQUENCE

  #undef USE_COUNTER
  #undef USE_DS18x20
  #undef USE_I2C
  #undef USE_ADE7953
  #undef USE_DHT
  #undef USE_IR_REMOTE
  #undef USE_IR_RECEIVE

  #undef USE_ENERGY_SENSOR
  #undef USE_ENERGY_MARGIN_DETECTION
  #undef USE_ENERGY_POWER_LIMIT
  #undef USE_ENERGY_DUMMY
  #undef USE_HLW8012
  #undef USE_CSE7766
  #undef USE_PZEM004T
  #undef USE_PZEM_AC
  #undef USE_PZEM_DC
  #undef USE_MCP39F501
  #undef USE_BL09XX
#endif

// -- Product: EZPlug V1 (ESP8266) ----------------
#ifdef EZPLUG_V1_BUILD
  #undef PROJECT
  #define PROJECT                    "EZPlug"
  #undef MODULE
  #define MODULE                     EZPLUG_V1
  #undef FALLBACK_MODULE
  #define FALLBACK_MODULE            EZPLUG_V1
  #undef MQTT_GRPTOPIC
  #define MQTT_GRPTOPIC              "ezplugs"
  #undef MQTT_POWER_FORMAT
  #define MQTT_POWER_FORMAT          true
  #undef FRIENDLY_NAME
  #define FRIENDLY_NAME              "EZPlug"
  #define USE_EMULATION_WEMO
  #undef OTA_URL
  #define OTA_URL                    "https://github.com/th3dstudio/EZHome/releases/latest/download/EZPlug.bin.gz"
  #define OTA_URL_BETA               "https://github.com/th3dstudio/EZHome/releases/download/beta/EZPlug.bin.gz"
#endif

// -- Product: EZPlug+ V1 (ESP8266) ---------------
#ifdef EZPLUG_PLUS_V1_BUILD
  #undef PROJECT
  #define PROJECT                    "EZPlug"
  #undef MODULE
  #define MODULE                     EZPLUG_PLUS_V1
  #undef FALLBACK_MODULE
  #define FALLBACK_MODULE            EZPLUG_PLUS_V1
  #undef MQTT_GRPTOPIC
  #define MQTT_GRPTOPIC              "ezplugs"
  #undef MQTT_POWER_FORMAT
  #define MQTT_POWER_FORMAT          true
  #undef FRIENDLY_NAME
  #define FRIENDLY_NAME              "EZPlug"
  #define USE_EMULATION_WEMO
  #define USE_ENERGY_SENSOR
  #define USE_ENERGY_MARGIN_DETECTION
  #define USE_ENERGY_POWER_LIMIT
  #define USE_HLW8012
  #undef OTA_URL
  #define OTA_URL                    "https://github.com/th3dstudio/EZHome/releases/latest/download/EZPlugPlus.bin.gz"
  #define OTA_URL_BETA               "https://github.com/th3dstudio/EZHome/releases/download/beta/EZPlugPlus.bin.gz"
#endif

// -- Product: EZBulb V1 (ESP8266) ----------------
#ifdef EZBULB_V1_BUILD
  #undef PROJECT
  #define PROJECT                    "EZBulb"
  #undef MODULE
  #define MODULE                     EZBULB_V1
  #undef FALLBACK_MODULE
  #define FALLBACK_MODULE            EZBULB_V1
  #undef MQTT_GRPTOPIC
  #define MQTT_GRPTOPIC              "ezbulbs"
  #undef MQTT_POWER_FORMAT
  #define MQTT_POWER_FORMAT          false
  #undef FRIENDLY_NAME
  #define FRIENDLY_NAME              "EZBulb"
  #undef DEFAULT_LIGHT_DIMMER
  #define DEFAULT_LIGHT_DIMMER       100
  #undef LIGHT_WHITE_BLEND_MODE
  #define LIGHT_WHITE_BLEND_MODE     true
  #define USE_DEVICE_GROUPS
  #define USE_DEVICE_GROUPS_SEND
  #define USE_LIGHT
  #define USE_LIGHT_PALETTE
  #define USE_LIGHT_VIRTUAL_CT
  #define USE_DGR_LIGHT_SEQUENCE
  #undef OTA_URL
  #define OTA_URL                    "https://github.com/th3dstudio/EZHome/releases/latest/download/EZBulb.bin.gz"
  #define OTA_URL_BETA               "https://github.com/th3dstudio/EZHome/releases/download/beta/EZBulb.bin.gz"
#endif

// -- Shared Minimal Fallback (ESP8266 HTTPS) -----
#ifdef EZHOME_MINIMAL_BUILD
  #undef PROJECT
  #define PROJECT                    "EZHome"
  #undef FRIENDLY_NAME
  #define FRIENDLY_NAME              "EZHome"
  #undef USE_WEB_STATUS_LINE
  #undef USE_ENHANCED_GUI_WIFI_SCAN
  #undef USE_PING
  #undef OTA_URL
  #define OTA_URL                    "https://github.com/th3dstudio/EZHome/releases/latest/download/EZHome-minimal.bin.gz"
  #define OTA_URL_BETA               "https://github.com/th3dstudio/EZHome/releases/download/beta/EZHome-minimal.bin.gz"
#endif

// -- Product: EZPlug V2 (ESP32-C3) ---------------
#ifdef EZPLUG_V2_BUILD
  #undef PROJECT
  #define PROJECT                    "EZPlugV2"
  #undef MODULE
  #define MODULE                     EZPLUG_V2
  #undef FALLBACK_MODULE
  #define FALLBACK_MODULE            EZPLUG_V2
  #undef MQTT_GRPTOPIC
  #define MQTT_GRPTOPIC              "ezplugs"
  #undef MQTT_POWER_FORMAT
  #define MQTT_POWER_FORMAT          true
  #undef FRIENDLY_NAME
  #define FRIENDLY_NAME              "EZPlug"
  #undef HOME_ASSISTANT_DISCOVERY_ENABLE
  #define HOME_ASSISTANT_DISCOVERY_ENABLE true
  #undef MATTER_ENABLED
  #define MATTER_ENABLED             true
  #undef OTA_URL
  #define OTA_URL                    "https://github.com/th3dstudio/EZHome/releases/latest/download/EZPlugV2.bin"
  #define OTA_URL_BETA               "https://github.com/th3dstudio/EZHome/releases/download/beta/EZPlugV2.bin"
#endif

#endif  // _USER_CONFIG_OVERRIDE_H_
