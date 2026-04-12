
#include "WDWDefaults.h"
#include "Throttle.h" 
#include <cstdio>
#include <cstring>

void WDWDefaults::apply(meshtastic_LocalConfig &config, meshtastic_LocalModuleConfig &moduleConfig, char* owner_short_name, char* owner_long_name, uint32_t device_id) {
    LOG_INFO("Applying WDW Defaults...");

    // 1. Device Config
    config.device.role = meshtastic_Config_DeviceConfig_Role_TAK_TRACKER;
    config.device.rebroadcast_mode = meshtastic_Config_DeviceConfig_RebroadcastMode_ALL;
    config.device.node_info_broadcast_secs = 7200; // 2 Hours
    config.device.buzzer_mode = meshtastic_Config_DeviceConfig_BuzzerMode_DISABLED;

    // 2. Position Config
    config.position.gps_enabled = true;
    config.position.gps_update_interval = 30; // Keep GPS hot
    config.position.position_broadcast_smart_enabled = true;
    config.position.broadcast_smart_minimum_distance = 25;
    config.position.broadcast_smart_minimum_interval_secs = 60;
    config.position.position_broadcast_secs = 600; // 10 mins if stationary
    // Explicitly set flags for ATAK (Altitude | Speed | Heading)
    config.position.position_flags = meshtastic_Config_PositionConfig_PositionFlags_ALTITUDE | 
                                     meshtastic_Config_PositionConfig_PositionFlags_SPEED | 
                                     meshtastic_Config_PositionConfig_PositionFlags_HEADING;

    // 3. Power Config
    config.power.is_power_saving = true;
    config.power.wait_bluetooth_secs = 60;
    
    // 4. Display Config
    config.display.screen_on_secs = 15; // User requested 15s
    config.display.wake_on_tap_or_motion = true;

    // 5. LoRa Config
    config.lora.region = meshtastic_Config_LoRaConfig_RegionCode_EU_868;
    config.lora.modem_preset = meshtastic_Config_LoRaConfig_ModemPreset_LONG_FAST;
    config.lora.hop_limit = 7;
    config.lora.tx_power = 0; // Max

    // 6. Bluetooth Config - DISABLED
    config.bluetooth.enabled = false;
    config.bluetooth.mode = meshtastic_Config_BluetoothConfig_PairingMode_RANDOM_PIN; // Irrelevant if disabled, but kept clean

    // 7. Module Config
    moduleConfig.neighbor_info.enabled = true;
    moduleConfig.neighbor_info.update_interval = 900;
    moduleConfig.telemetry.device_update_interval = 900;

    // 8. Auto-Generated Name: WDW-Tracker-xxxx
    // Extract last 4 hex digits of device ID
    snprintf(owner_short_name, 5, "%04x", device_id & 0xFFFF);
    snprintf(owner_long_name, 40, "WDW-Tracker-%04x", device_id & 0xFFFF);

    LOG_INFO("WDW Defaults Applied. Name: %s", owner_long_name);
}

void WDWDefaults::applyCannedMessages(char* messagesBuffer, size_t bufferSize) {
    // Only apply if buffer is empty or matches old default
    const char* oldDefault = "Contact|Moving|Halt|Enemy Spotted|Objective Complete|Need Medics|Need Ammo|RTB";
    // WDW: Removed forced EMERGENZA. Added [cot] example to defaults.
    
    if (strlen(messagesBuffer) == 0 || strcmp(messagesBuffer, oldDefault) == 0) {
        LOG_INFO("Applying WDW Default Canned Messages");
        // We include a sample message with [cot] so the user knows it's available
        snprintf(messagesBuffer, bufferSize, "Contact|Moving|Halt|Enemy Spotted|Objective Complete|Need Medics|Need Ammo|RTB|Need Evac at [cot]");
    } 
}

bool WDWDefaults::shouldAutoFavorite(const char* short_name) {
    if (!short_name || short_name[0] == '\0')
        return false;

    // Case-insensitive prefix match for command nodes ("OC") and repeaters ("RPT")
    if (strncasecmp(short_name, "OC", 2) == 0)
        return true;
    if (strncasecmp(short_name, "RPT", 3) == 0)
        return true;

    return false;
}
