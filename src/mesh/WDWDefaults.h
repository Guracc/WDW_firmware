
#pragma once
#include "configuration.h"
#include "mesh/generated/meshtastic/localonly.pb.h"

/**
 * WDW Firmware Defaults
 * Encapsulates custom logic for "Plug n Play" Trackers.
 */
class WDWDefaults {
public:
    /**
     * Apply WDW specific defaults to the device configuration.
     * This should be called *after* standard defaults are applied.
     * 
     * @param config Reference to the main configuration struct
     * @param moduleConfig Reference to the module configuration struct
     * @param owner_short_name Pointer to the owner short name buffer
     * @param owner_long_name Pointer to the owner long name buffer
     * @param device_id The unique device ID (from NodeDB)
     */
    static void apply(meshtastic_LocalConfig &config, meshtastic_LocalModuleConfig &moduleConfig, char* owner_short_name, char* owner_long_name, uint32_t device_id);

    /**
     * Apply default Canned Messages if none exist.
     * 
     * @param messagesBuffer Pointer to the Canned Message buffer
     * @param bufferSize Size of the buffer
     */
    static void applyCannedMessages(char* messagesBuffer, size_t bufferSize);

    /**
     * Check if a node should be auto-favourited based on its short name.
     * Matches prefixes: "OC" (command), "RPT" (repeater).
     *
     * @param short_name The node's short name
     * @return true if the node should be auto-favourited
     */
    static bool shouldAutoFavorite(const char* short_name);
};
