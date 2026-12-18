//This message is handled by the Admin module and is responsible for all settings/channel read/write operations. This message is used to do settings operations to both remote AND local nodes. (Prior to 1.2 these operations were done via special ToRadio operations)

message AdminMessage {
	// The node generates this key and sends it with any get_x_response packets.
	// The client MUST include the same key with any set_x commands. Key expires after 300 seconds.
	// Prevents replay attacks for admin messages.
	bytes session_passkey = 101;
	oneof payload_variant {
		// Send the specified channel in the response to this message
		// NOTE: This field is sent with the channel index + 1 (to ensure we never try to send 'zero' - which protobufs treats as not present)
		uint32 get_channel_request = 1;
		// TODO: REPLACE
		Channel get_channel_response = 2;
		// Send the current owner data in the response to this message.
		bool get_owner_request = 3;
		// TODO: REPLACE
		User get_owner_response = 4;
		// Ask for the following config data to be sent
		AdminMessage.ConfigType get_config_request = 5;
		// Send the current Config in the response to this message.
		Config get_config_response = 6;
		// Ask for the following config data to be sent
		AdminMessage.ModuleConfigType get_module_config_request = 7;
		// Send the current Config in the response to this message.
		ModuleConfig get_module_config_response = 8;
		// Get the Canned Message Module messages in the response to this message.
		bool get_canned_message_module_messages_request = 10;
		// Get the Canned Message Module messages in the response to this message.
		string get_canned_message_module_messages_response = 11;
		// Request the node to send device metadata (firmware, protobuf version, etc)
		bool get_device_metadata_request = 12;
		// Device metadata response
		DeviceMetadata get_device_metadata_response = 13;
		// Get the Ringtone in the response to this message.
		bool get_ringtone_request = 14;
		// Get the Ringtone in the response to this message.
		string get_ringtone_response = 15;
		// Request the node to send it's connection status
		bool get_device_connection_status_request = 16;
		// Device connection status response
		DeviceConnectionStatus get_device_connection_status_response = 17;
		// Setup a node for licensed amateur (ham) radio operation
		HamParameters set_ham_mode = 18;
		// Get the mesh's nodes with their available gpio pins for RemoteHardware module use
		bool get_node_remote_hardware_pins_request = 19;
		// Respond with the mesh's nodes with their available gpio pins for RemoteHardware module use
		NodeRemoteHardwarePinsResponse get_node_remote_hardware_pins_response = 20;
		// Enter (UF2) DFU mode
		// Only implemented on NRF52 currently
		bool enter_dfu_mode_request = 21;
		// Delete the file by the specified path from the device
		string delete_file_request = 22;
		// Set zero and offset for scale chips
		uint32 set_scale = 23;
		// Set the owner for this node
		User set_owner = 32;
		// Set channels (using the new API).
		// A special channel is the "primary channel".
		// The other records are secondary channels.
		// Note: only one channel can be marked as primary.
		// If the client sets a particular channel to be primary, the previous channel will be set to SECONDARY automatically.
		Channel set_channel = 33;
		// Set the current Config
		Config set_config = 34;
		// Set the current Config
		ModuleConfig set_module_config = 35;
		// Set the Canned Message Module messages text.
		string set_canned_message_module_messages = 36;
		// Set the ringtone for ExternalNotification.
		string set_ringtone_message = 37;
		// Remove the node by the specified node-num from the NodeDB on the device
		uint32 remove_by_nodenum = 38;
		// Set specified node-num to be favorited on the NodeDB on the device
		uint32 set_favorite_node = 39;
		// Set specified node-num to be un-favorited on the NodeDB on the device
		uint32 remove_favorite_node = 40;
		// Set fixed position data on the node and then set the position.fixed_position = true
		Position set_fixed_position = 41;
		// Clear fixed position coordinates and then set position.fixed_position = false
		bool remove_fixed_position = 42;
		// Set time only on the node
		// Convenience method to set the time on the node (as Net quality) without any other position data
		fixed32 set_time_only = 43;
		// Begins an edit transaction for config, module config, owner, and channel settings changes
		// This will delay the standard *implicit* save to the file system and subsequent reboot behavior until committed (commit_edit_settings)
		bool begin_edit_settings = 64;
		// Commits an open transaction for any edits made to config, module config, owner, and channel settings
		bool commit_edit_settings = 65;
		// Tell the node to factory reset config everything; all device state and configuration will be returned to factory defaults and BLE bonds will be cleared.
		int32 factory_reset_device = 94;
		// Tell the node to reboot into the OTA Firmware in this many seconds (or <0 to cancel reboot)
		// Only Implemented for ESP32 Devices. This needs to be issued to send a new main firmware via bluetooth.
		int32 reboot_ota_seconds = 95;
		// This message is only supported for the simulator Portduino build.
		// If received the simulator will exit successfully.
		bool exit_simulator = 96;
		// Tell the node to reboot in this many seconds (or <0 to cancel reboot)
		int32 reboot_seconds = 97;
		// Tell the node to shutdown in this many seconds (or <0 to cancel shutdown)
		int32 shutdown_seconds = 98;
		// Tell the node to factory reset config; all device state and configuration will be returned to factory defaults; BLE bonds will be preserved.
		int32 factory_reset_config = 99;
		// Tell the node to reset the nodedb.
		int32 nodedb_reset = 100;
	};
}
enum ConfigType {
	// TODO: REPLACE
	DEVICE_CONFIG = 0;
	// TODO: REPLACE
	POSITION_CONFIG = 1;
	// TODO: REPLACE
	POWER_CONFIG = 2;
	// TODO: REPLACE
	NETWORK_CONFIG = 3;
	// TODO: REPLACE
	DISPLAY_CONFIG = 4;
	// TODO: REPLACE
	LORA_CONFIG = 5;
	// TODO: REPLACE
	BLUETOOTH_CONFIG = 6;
	// TODO: REPLACE
	SECURITY_CONFIG = 7;
	SESSIONKEY_CONFIG = 8;
}
enum ModuleConfigType {
	// TODO: REPLACE
	MQTT_CONFIG = 0;
	// TODO: REPLACE
	SERIAL_CONFIG = 1;
	// TODO: REPLACE
	EXTNOTIF_CONFIG = 2;
	// TODO: REPLACE
	STOREFORWARD_CONFIG = 3;
	// TODO: REPLACE
	RANGETEST_CONFIG = 4;
	// TODO: REPLACE
	TELEMETRY_CONFIG = 5;
	// TODO: REPLACE
	CANNEDMSG_CONFIG = 6;
	// TODO: REPLACE
	AUDIO_CONFIG = 7;
	// TODO: REPLACE
	REMOTEHARDWARE_CONFIG = 8;
	// TODO: REPLACE
	NEIGHBORINFO_CONFIG = 9;
	// TODO: REPLACE
	AMBIENTLIGHTING_CONFIG = 10;
	// TODO: REPLACE
	DETECTIONSENSOR_CONFIG = 11;
	// TODO: REPLACE
	PAXCOUNTER_CONFIG = 12;
}
message AirQualityMetrics {
	// Concentration Units Standard PM1.0
	optional uint32 pm10_standard = 1;
	// Concentration Units Standard PM2.5
	optional uint32 pm25_standard = 2;
	// Concentration Units Standard PM10.0
	optional uint32 pm100_standard = 3;
	// Concentration Units Environmental PM1.0
	optional uint32 pm10_environmental = 4;
	// Concentration Units Environmental PM2.5
	optional uint32 pm25_environmental = 5;
	// Concentration Units Environmental PM10.0
	optional uint32 pm100_environmental = 6;
	// 0.3um Particle Count
	optional uint32 particles_03um = 7;
	// 0.5um Particle Count
	optional uint32 particles_05um = 8;
	// 1.0um Particle Count
	optional uint32 particles_10um = 9;
	// 2.5um Particle Count
	optional uint32 particles_25um = 10;
	// 5.0um Particle Count
	optional uint32 particles_50um = 11;
	// 10.0um Particle Count
	optional uint32 particles_100um = 12;
}
message BluetoothConnectionStatus {
	// The pairing PIN for bluetooth
	uint32 pin = 1;
	// RSSI of bluetooth connection
	int32 rssi = 2;
	// Whether the device has an active connection or not
	bool is_connected = 3;
}
message CannedMessageModuleConfig {
	// Predefined messages for canned message module separated by '|' characters.
	string messages = 1;
}
message Channel {
	// The index of this channel in the channel table (from 0 to MAX_NUM_CHANNELS-1)
	// (Someday - not currently implemented) An index of -1 could be used to mean "set by name",
	// in which case the target node will find and set the channel by settings.name.
	int32 index = 1;
	// The new settings, or NULL to disable that channel
	ChannelSettings settings = 2;
	// TODO: REPLACE
	Channel.Role role = 3;
}
enum Role {
	// This channel is not in use right now
	DISABLED = 0;
	// This channel is used to set the frequency for the radio - all other enabled channels must be SECONDARY
	PRIMARY = 1;
	// Secondary channels are only used for encryption/decryption/authentication purposes.
	// Their radio settings (freq etc) are ignored, only psk is used.
	SECONDARY = 2;
}
message ChannelFile {
	// The channels our node knows about
	repeated Channel channels = 1;
	// A version integer used to invalidate old save files when we make
	// incompatible changes This integer is set at build time and is private to
	// NodeDB.cpp in the device code.
	uint32 version = 2;
}
message ChannelSet {
	// Channel list with settings
	repeated ChannelSettings settings = 1;
	// LoRa config
	Config.LoRaConfig lora_config = 2;
}
message ChannelSettings {
	// Deprecated in favor of LoraConfig.channel_num
	uint32 channel_num = 1 [deprecated = true];
	// A simple pre-shared key for now for crypto.
	// Must be either 0 bytes (no crypto), 16 bytes (AES128), or 32 bytes (AES256).
	// A special shorthand is used for 1 byte long psks.
	// These psks should be treated as only minimally secure,
	// because they are listed in this source code.
	// Those bytes are mapped using the following scheme:
	// `0` = No crypto
	// `1` = The special "default" channel key: {0xd4, 0xf1, 0xbb, 0x3a, 0x20, 0x29, 0x07, 0x59, 0xf0, 0xbc, 0xff, 0xab, 0xcf, 0x4e, 0x69, 0x01}
	// `2` through 10 = The default channel key, except with 1 through 9 added to the last byte.
	// Shown to user as simple1 through 10
	bytes psk = 2;
	// A SHORT name that will be packed into the URL.
	// Less than 12 bytes.
	// Something for end users to call the channel
	// If this is the empty string it is assumed that this channel
	// is the special (minimally secure) "Default"channel.
	// In user interfaces it should be rendered as a local language translation of "X".
	// For channel_num hashing empty string will be treated as "X".
	// Where "X" is selected based on the English words listed above for ModemPreset
	string name = 3;
	// Used to construct a globally unique channel ID.
	// The full globally unique ID will be: "name.id" where ID is shown as base36.
	// Assuming that the number of meshtastic users is below 20K (true for a long time)
	// the chance of this 64 bit random number colliding with anyone else is super low.
	// And the penalty for collision is low as well, it just means that anyone trying to decrypt channel messages might need to
	// try multiple candidate channels.
	// Any time a non wire compatible change is made to a channel, this field should be regenerated.
	// There are a small number of 'special' globally known (and fairly) insecure standard channels.
	// Those channels do not have a numeric id included in the settings, but instead it is pulled from
	// a table of well known IDs.
	// (see Well Known Channels FIXME)
	fixed32 id = 4;
	// If true, messages on the mesh will be sent to the *public* internet by any gateway ndoe
	bool uplink_enabled = 5;
	// If true, messages seen on the internet will be forwarded to the local mesh.
	bool downlink_enabled = 6;
	// Per-channel module settings.
	ModuleSettings module_settings = 7;
}
ChunkedPayload
Copy URL
meshtastic/mesh.proto
Copy to clipboard
message ChunkedPayload {
	// The ID of the entire payload
	uint32 payload_id = 1;
	// The total number of chunks in the payload
	uint32 chunk_count = 2;
	// The current chunk index in the total
	uint32 chunk_index = 3;
	// The binary data of the current chunk
	bytes payload_chunk = 4;
}
ChunkedPayloadResponse
Copy URL
meshtastic/mesh.proto
Copy to clipboard
Responses to a ChunkedPayload request

message ChunkedPayloadResponse {
	// The ID of the entire payload
	uint32 payload_id = 1;
	oneof payload_variant {
		// Request to transfer chunked payload
		bool request_transfer = 2;
		// Accept the transfer chunked payload
		bool accept_transfer = 3;
		// Request missing indexes in the chunked payload
		resend_chunks resend_chunks = 4;
	};
}
ClientNotification
Copy URL
meshtastic/mesh.proto
Copy to clipboard
A notification message from the device to the client To be used for important messages that should to be displayed to the user in the form of push notifications or validation messages when saving invalid configuration.

message ClientNotification {
	// The id of the packet we're notifying in response to
	optional uint32 reply_id = 1;
	// Seconds since 1970 - or 0 for unknown/unset
	fixed32 time = 2;
	// The level type of notification
	LogRecord.Level level = 3;
	// The message body of the notification
	string message = 4;
}
Compressed
Copy URL
meshtastic/mesh.proto
Copy to clipboard
Compressed message payload

message Compressed {
	// PortNum to determine the how to handle the compressed payload.
	PortNum portnum = 1;
	// Compressed data.
	bytes data = 2;
}
Config
Copy URL
meshtastic/config.proto
Copy to clipboard
message Config {
	oneof payload_variant {
		Config.DeviceConfig device = 1;
		Config.PositionConfig position = 2;
		Config.PowerConfig power = 3;
		Config.NetworkConfig network = 4;
		Config.DisplayConfig display = 5;
		Config.LoRaConfig lora = 6;
		Config.BluetoothConfig bluetooth = 7;
		Config.SecurityConfig security = 8;
		Config.SessionkeyConfig sessionkey = 9;
	};
}
Config.BluetoothConfig
Copy URL
meshtastic/config.proto
Copy to clipboard
message BluetoothConfig {
	// Enable Bluetooth on the device
	bool enabled = 1;
	// Determines the pairing strategy for the device
	Config.BluetoothConfig.PairingMode mode = 2;
	// Specified PIN for PairingMode.FixedPin
	uint32 fixed_pin = 3;
}
Config.BluetoothConfig.PairingMode
Copy URL
meshtastic/config.proto
Copy to clipboard
enum PairingMode {
	// Device generates a random PIN that will be shown on the screen of the device for pairing
	RANDOM_PIN = 0;
	// Device requires a specified fixed PIN for pairing
	FIXED_PIN = 1;
	// Device requires no PIN for pairing
	NO_PIN = 2;
}
Config.DeviceConfig
Copy URL
meshtastic/config.proto
Copy to clipboard
Configuration

message DeviceConfig {
	// Sets the role of node
	Config.DeviceConfig.Role role = 1;
	// Disabling this will disable the SerialConsole by not initilizing the StreamAPI
	// Moved to SecurityConfig
	bool serial_enabled = 2 [deprecated = true];
	// For boards without a hard wired button, this is the pin number that will be used
	// Boards that have more than one button can swap the function with this one. defaults to BUTTON_PIN if defined.
	uint32 button_gpio = 4;
	// For boards without a PWM buzzer, this is the pin number that will be used
	// Defaults to PIN_BUZZER if defined.
	uint32 buzzer_gpio = 5;
	// Sets the role of node
	Config.DeviceConfig.RebroadcastMode rebroadcast_mode = 6;
	// Send our nodeinfo this often
	// Defaults to 900 Seconds (15 minutes)
	uint32 node_info_broadcast_secs = 7;
	// Treat double tap interrupt on supported accelerometers as a button press if set to true
	bool double_tap_as_button_press = 8;
	// If true, device is considered to be "managed" by a mesh administrator
	// Clients should then limit available configuration and administrative options inside the user interface
	// Moved to SecurityConfig
	bool is_managed = 9 [deprecated = true];
	// Disables the triple-press of user button to enable or disable GPS
	bool disable_triple_click = 10;
	// POSIX Timezone definition string from https://github.com/nayarsystems/posix_tz_db/blob/master/zones.csv.
	string tzdef = 11;
	// If true, disable the default blinking LED (LED_PIN) behavior on the device
	bool led_heartbeat_disabled = 12;
}
Config.DeviceConfig.RebroadcastMode
Copy URL
meshtastic/config.proto
Copy to clipboard
Defines the device's behavior for how messages are rebroadcast

enum RebroadcastMode {
	// Default behavior.
	// Rebroadcast any observed message, if it was on our private channel or from another mesh with the same lora params.
	ALL = 0;
	// Same as behavior as ALL but skips packet decoding and simply rebroadcasts them.
	// Only available in Repeater role. Setting this on any other roles will result in ALL behavior.
	ALL_SKIP_DECODING = 1;
	// Ignores observed messages from foreign meshes that are open or those which it cannot decrypt.
	// Only rebroadcasts message on the nodes local primary / secondary channels.
	LOCAL_ONLY = 2;
	// Ignores observed messages from foreign meshes like LOCAL_ONLY,
	// but takes it step further by also ignoring messages from nodenums not in the node's known list (NodeDB)
	KNOWN_ONLY = 3;
}
Config.DeviceConfig.Role
Copy URL
meshtastic/config.proto
Copy to clipboard
Defines the device's role on the Mesh network

enum Role {
	// Description: App connected or stand alone messaging device.
	// Technical Details: Default Role
	CLIENT = 0;
	// Description: Device that does not forward packets from other devices.
	CLIENT_MUTE = 1;
	// Description: Infrastructure node for extending network coverage by relaying messages. Visible in Nodes list.
	// Technical Details: Mesh packets will prefer to be routed over this node. This node will not be used by client apps.
	//   The wifi radio and the oled screen will be put to sleep.
	//   This mode may still potentially have higher power usage due to it's preference in message rebroadcasting on the mesh.
	ROUTER = 2;
	ROUTER_CLIENT = 3 [deprecated = true];
	// Description: Infrastructure node for extending network coverage by relaying messages with minimal overhead. Not visible in Nodes list.
	// Technical Details: Mesh packets will simply be rebroadcasted over this node. Nodes configured with this role will not originate NodeInfo, Position, Telemetry
	//   or any other packet type. They will simply rebroadcast any mesh packets on the same frequency, channel num, spread factor, and coding rate.
	REPEATER = 4;
	// Description: Broadcasts GPS position packets as priority.
	// Technical Details: Position Mesh packets will be prioritized higher and sent more frequently by default.
	//   When used in conjunction with power.is_power_saving = true, nodes will wake up,
	//   send position, and then sleep for position.position_broadcast_secs seconds.
	TRACKER = 5;
	// Description: Broadcasts telemetry packets as priority.
	// Technical Details: Telemetry Mesh packets will be prioritized higher and sent more frequently by default.
	//   When used in conjunction with power.is_power_saving = true, nodes will wake up,
	//   send environment telemetry, and then sleep for telemetry.environment_update_interval seconds.
	SENSOR = 6;
	// Description: Optimized for ATAK system communication and reduces routine broadcasts.
	// Technical Details: Used for nodes dedicated for connection to an ATAK EUD.
	//    Turns off many of the routine broadcasts to favor CoT packet stream
	//    from the Meshtastic ATAK plugin -> IMeshService -> Node
	TAK = 7;
	// Description: Device that only broadcasts as needed for stealth or power savings.
	// Technical Details: Used for nodes that "only speak when spoken to"
	//    Turns all of the routine broadcasts but allows for ad-hoc communication
	//    Still rebroadcasts, but with local only rebroadcast mode (known meshes only)
	//    Can be used for clandestine operation or to dramatically reduce airtime / power consumption
	CLIENT_HIDDEN = 8;
	// Description: Broadcasts location as message to default channel regularly for to assist with device recovery.
	// Technical Details: Used to automatically send a text message to the mesh
	//    with the current position of the device on a frequent interval:
	//    "I'm lost! Position: lat / long"
	LOST_AND_FOUND = 9;
	// Description: Enables automatic TAK PLI broadcasts and reduces routine broadcasts.
	// Technical Details: Turns off many of the routine broadcasts to favor ATAK CoT packet stream
	//    and automatic TAK PLI (position location information) broadcasts.
	//    Uses position module configuration to determine TAK PLI broadcast interval.
	TAK_TRACKER = 10;
}

Config.LoRaConfig
Copy URL
meshtastic/config.proto
Copy to clipboard
Lora Config

message LoRaConfig {
	// When enabled, the `modem_preset` fields will be adhered to, else the `bandwidth`/`spread_factor`/`coding_rate`
	// will be taked from their respective manually defined fields
	bool use_preset = 1;
	// Either modem_config or bandwidth/spreading/coding will be specified - NOT BOTH.
	// As a heuristic: If bandwidth is specified, do not use modem_config.
	// Because protobufs take ZERO space when the value is zero this works out nicely.
	// This value is replaced by bandwidth/spread_factor/coding_rate.
	// If you'd like to experiment with other options add them to MeshRadio.cpp in the device code.
	Config.LoRaConfig.ModemPreset modem_preset = 2;
	// Bandwidth in MHz
	// Certain bandwidth numbers are 'special' and will be converted to the
	// appropriate floating point value: 31 -> 31.25MHz
	uint32 bandwidth = 3;
	// A number from 7 to 12.
	// Indicates number of chirps per symbol as 1<<spread_factor.
	uint32 spread_factor = 4;
	// The denominator of the coding rate.
	// ie for 4/5, the value is 5. 4/8 the value is 8.
	uint32 coding_rate = 5;
	// This parameter is for advanced users with advanced test equipment, we do not recommend most users use it.
	// A frequency offset that is added to to the calculated band center frequency.
	// Used to correct for crystal calibration errors.
	float frequency_offset = 6;
	// The region code for the radio (US, CN, EU433, etc...)
	Config.LoRaConfig.RegionCode region = 7;
	// Maximum number of hops. This can't be greater than 7.
	// Default of 3
	// Attempting to set a value > 7 results in the default
	uint32 hop_limit = 8;
	// Disable TX from the LoRa radio. Useful for hot-swapping antennas and other tests.
	// Defaults to false
	bool tx_enabled = 9;
	// If zero, then use default max legal continuous power (ie. something that won't
	// burn out the radio hardware)
	// In most cases you should use zero here.
	// Units are in dBm.
	int32 tx_power = 10;
	// This controls the actual hardware frequency the radio transmits on.
	// Most users should never need to be exposed to this field/concept.
	// A channel number between 1 and NUM_CHANNELS (whatever the max is in the current region).
	// If ZERO then the rule is "use the old channel name hash based
	// algorithm to derive the channel number")
	// If using the hash algorithm the channel number will be: hash(channel_name) %
	// NUM_CHANNELS (Where num channels depends on the regulatory region).
	uint32 channel_num = 11;
	// If true, duty cycle limits will be exceeded and thus you're possibly not following
	// the local regulations if you're not a HAM.
	// Has no effect if the duty cycle of the used region is 100%.
	bool override_duty_cycle = 12;
	// If true, sets RX boosted gain mode on SX126X based radios
	bool sx126x_rx_boosted_gain = 13;
	// This parameter is for advanced users and licensed HAM radio operators.
	// Ignore Channel Calculation and use this frequency instead. The frequency_offset
	// will still be applied. This will allow you to use out-of-band frequencies.
	// Please respect your local laws and regulations. If you are a HAM, make sure you
	// enable HAM mode and turn off encryption.
	float override_frequency = 14;
	// If true, disable the build-in PA FAN using pin define in RF95_FAN_EN.
	bool pa_fan_disabled = 15;
	// For testing it is useful sometimes to force a node to never listen to
	// particular other nodes (simulating radio out of range). All nodenums listed
	// in ignore_incoming will have packets they send dropped on receive (by router.cpp)
	repeated uint32 ignore_incoming = 103;
	// If true, the device will not process any packets received via LoRa that passed via MQTT anywhere on the path towards it.
	bool ignore_mqtt = 104;
	// Sets the ok_to_mqtt bit on outgoing packets
	bool config_ok_to_mqtt = 105;
}
Config.LoRaConfig.ModemPreset
Copy URL
meshtastic/config.proto
Copy to clipboard
Standard predefined channel settings Note: these mappings must match ModemPreset Choice in the device code.

enum ModemPreset {
	// Long Range - Fast
	LONG_FAST = 0;
	// Long Range - Slow
	LONG_SLOW = 1;
	// Very Long Range - Slow
	// Deprecated in 2.5: Works only with txco and is unusably slow
	VERY_LONG_SLOW = 2 [deprecated = true];
	// Medium Range - Slow
	MEDIUM_SLOW = 3;
	// Medium Range - Fast
	MEDIUM_FAST = 4;
	// Short Range - Slow
	SHORT_SLOW = 5;
	// Short Range - Fast
	SHORT_FAST = 6;
	// Long Range - Moderately Fast
	LONG_MODERATE = 7;
	// Short Range - Turbo
	// This is the fastest preset and the only one with 500kHz bandwidth.
	// It is not legal to use in all regions due to this wider bandwidth.
	SHORT_TURBO = 8;
}

Config.SecurityConfig
Copy URL
meshtastic/config.proto
Copy to clipboard
message SecurityConfig {
	// The public key of the user's device.
	// Sent out to other nodes on the mesh to allow them to compute a shared secret key.
	bytes public_key = 1;
	// The private key of the device.
	// Used to create a shared key with a remote device.
	bytes private_key = 2;
	// The public key authorized to send admin messages to this node.
	repeated bytes admin_key = 3;
	// If true, device is considered to be "managed" by a mesh administrator via admin messages
	// Device is managed by a mesh administrator.
	bool is_managed = 4;
	// Serial Console over the Stream API."
	bool serial_enabled = 5;
	// By default we turn off logging as soon as an API client connects (to keep shared serial link quiet).
	// Output live debug logging over serial or bluetooth is set to true.
	bool debug_log_api_enabled = 6;
	// Allow incoming device control over the insecure legacy admin channel.
	bool admin_channel_enabled = 8;
}


enum Constants {
	// First enum must be zero, and we are just using this enum to
	// pass int constants between two very different environments
	ZERO = 0;
	// From mesh.options
	// note: this payload length is ONLY the bytes that are sent inside of the Data protobuf (excluding protobuf overhead). The 16 byte header is
	// outside of this envelope
	DATA_PAYLOAD_LEN = 237;
}

CriticalErrorCode
Copy URL
meshtastic/mesh.proto
Copy to clipboard
Error codes for critical errors The device might report these fault codes on the screen. If you encounter a fault code, please post on the meshtastic.discourse.group and we'll try to help.


Data
Copy URL
meshtastic/mesh.proto
Copy to clipboard
(Formerly called SubPacket) The payload portion fo a packet, this is the actual bytes that are sent inside a radio packet (because from/to are broken out by the comms library)

message Data {
	// Formerly named typ and of type Type
	PortNum portnum = 1;
	// TODO: REPLACE
	bytes payload = 2;
	// Not normally used, but for testing a sender can request that recipient
	// responds in kind (i.e. if it received a position, it should unicast back it's position).
	// Note: that if you set this on a broadcast you will receive many replies.
	bool want_response = 3;
	// The address of the destination node.
	// This field is is filled in by the mesh radio device software, application
	// layer software should never need it.
	// RouteDiscovery messages _must_ populate this.
	// Other message types might need to if they are doing multihop routing.
	fixed32 dest = 4;
	// The address of the original sender for this message.
	// This field should _only_ be populated for reliable multihop packets (to keep
	// packets small).
	fixed32 source = 5;
	// Only used in routing or response messages.
	// Indicates the original message ID that this message is reporting failure on. (formerly called original_id)
	fixed32 request_id = 6;
	// If set, this message is intened to be a reply to a previously sent message with the defined id.
	fixed32 reply_id = 7;
	// Defaults to false. If true, then what is in the payload should be treated as an emoji like giving
	// a message a heart or poop emoji.
	fixed32 emoji = 8;
	// Bitfield for extra flags. First use is to indicate that user approves the packet being uploaded to MQTT.
	optional uint32 bitfield = 9;
}



message DeviceMetrics {
	// 0-100 (>100 means powered)
	optional uint32 battery_level = 1;
	// Voltage measured
	optional float voltage = 2;
	// Utilization for the current channel, including well formed TX, RX and malformed RX (aka noise).
	optional float channel_utilization = 3;
	// Percent of airtime for transmission used within the last hour.
	optional float air_util_tx = 4;
	// How long the device has been running since the last reboot (in seconds)
	optional uint32 uptime_seconds = 5;
}

message DeviceProfile {
	// Long name for the node
	optional string long_name = 1;
	// Short name of the node
	optional string short_name = 2;
	// The url of the channels from our node
	optional string channel_url = 3;
	// The Config of the node
	optional LocalConfig config = 4;
	// The ModuleConfig of the node
	optional LocalModuleConfig module_config = 5;
	// Fixed position data
	optional Position fixed_position = 6;
	// Ringtone for ExternalNotification
	optional string ringtone = 7;
	// Predefined messages for CannedMessage
	optional string canned_messages = 8;
}


message EnvironmentMetrics {
	// Temperature measured
	optional float temperature = 1;
	// Relative humidity percent measured
	optional float relative_humidity = 2;
	// Barometric pressure in hPA measured
	optional float barometric_pressure = 3;
	// Gas resistance in MOhm measured
	optional float gas_resistance = 4;
	// Voltage measured (To be depreciated in favor of PowerMetrics in Meshtastic 3.x)
	optional float voltage = 5;
	// Current measured (To be depreciated in favor of PowerMetrics in Meshtastic 3.x)
	optional float current = 6;
	// relative scale IAQ value as measured by Bosch BME680 . value 0-500.
	// Belongs to Air Quality but is not particle but VOC measurement. Other VOC values can also be put in here.
	optional uint32 iaq = 7;
	// RCWL9620 Doppler Radar Distance Sensor, used for water level detection. Float value in mm.
	optional float distance = 8;
	// VEML7700 high accuracy ambient light(Lux) digital 16-bit resolution sensor.
	optional float lux = 9;
	// VEML7700 high accuracy white light(irradiance) not calibrated digital 16-bit resolution sensor.
	optional float white_lux = 10;
	// Infrared lux
	optional float ir_lux = 11;
	// Ultraviolet lux
	optional float uv_lux = 12;
	// Wind direction in degrees
	// 0 degrees = North, 90 = East, etc...
	optional uint32 wind_direction = 13;
	// Wind speed in m/s
	optional float wind_speed = 14;
	// Weight in KG
	optional float weight = 15;
	// Wind gust in m/s
	optional float wind_gust = 16;
	// Wind lull in m/s
	optional float wind_lull = 17;
}


message FileInfo {
	// The fully qualified path of the file
	string file_name = 1;
	// The size of the file in bytes
	uint32 size_bytes = 2;
}

message FromRadio {
	// The packet id, used to allow the phone to request missing read packets from the FIFO,
	// see our bluetooth docs
	uint32 id = 1;
	oneof payload_variant {
		// Log levels, chosen to match python logging conventions.
		MeshPacket packet = 2;
		// Tells the phone what our node number is, can be -1 if we've not yet joined a mesh.
		// NOTE: This ID must not change - to keep (minimal) compatibility with <1.2 version of android apps.
		MyNodeInfo my_info = 3;
		// One packet is sent for each node in the on radio DB
		// starts over with the first node in our DB
		NodeInfo node_info = 4;
		// Include a part of the config (was: RadioConfig radio)
		Config config = 5;
		// Set to send debug console output over our protobuf stream
		LogRecord log_record = 6;
		// Sent as true once the device has finished sending all of the responses to want_config
		// recipient should check if this ID matches our original request nonce, if
		// not, it means your config responses haven't started yet.
		// NOTE: This ID must not change - to keep (minimal) compatibility with <1.2 version of android apps.
		uint32 config_complete_id = 7;
		// Sent to tell clients the radio has just rebooted.
		// Set to true if present.
		// Not used on all transports, currently just used for the serial console.
		// NOTE: This ID must not change - to keep (minimal) compatibility with <1.2 version of android apps.
		bool rebooted = 8;
		// Include module config
		ModuleConfig moduleConfig = 9;
		// One packet is sent for each channel
		Channel channel = 10;
		// Queue status info
		QueueStatus queueStatus = 11;
		// File Transfer Chunk
		XModem xmodemPacket = 12;
		// Device metadata message
		DeviceMetadata metadata = 13;
		// MQTT Client Proxy Message (device sending to client / phone for publishing to MQTT)
		MqttClientProxyMessage mqttClientProxyMessage = 14;
		// File system manifest messages
		FileInfo fileInfo = 15;
		// Notification message to the client
		ClientNotification clientNotification = 16;
	};
}

enum HardwareModel {
	// TODO: REPLACE
	UNSET = 0;
	// TODO: REPLACE
	TLORA_V2 = 1;
	// TODO: REPLACE
	TLORA_V1 = 2;
	// TODO: REPLACE
	TLORA_V2_1_1P6 = 3;
	// TODO: REPLACE
	TBEAM = 4;
	// The original heltec WiFi_Lora_32_V2, which had battery voltage sensing hooked to GPIO 13
	// (see HELTEC_V2 for the new version).
	HELTEC_V2_0 = 5;
	// TODO: REPLACE
	TBEAM_V0P7 = 6;
	// TODO: REPLACE
	T_ECHO = 7;
	// TODO: REPLACE
	TLORA_V1_1P3 = 8;
	// TODO: REPLACE
	RAK4631 = 9;
	// The new version of the heltec WiFi_Lora_32_V2 board that has battery sensing hooked to GPIO 37.
	// Sadly they did not update anything on the silkscreen to identify this board
	HELTEC_V2_1 = 10;
	// Ancient heltec WiFi_Lora_32 board
	HELTEC_V1 = 11;
	// New T-BEAM with ESP32-S3 CPU
	LILYGO_TBEAM_S3_CORE = 12;
	// RAK WisBlock ESP32 core: https://docs.rakwireless.com/Product-Categories/WisBlock/RAK11200/Overview/
	RAK11200 = 13;
	// B&Q Consulting Nano Edition G1: https://uniteng.com/wiki/doku.php?id=meshtastic:nano
	NANO_G1 = 14;
	// TODO: REPLACE
	TLORA_V2_1_1P8 = 15;
	// TODO: REPLACE
	TLORA_T3_S3 = 16;
	// B&Q Consulting Nano G1 Explorer: https://wiki.uniteng.com/en/meshtastic/nano-g1-explorer
	NANO_G1_EXPLORER = 17;
	// B&Q Consulting Nano G2 Ultra: https://wiki.uniteng.com/en/meshtastic/nano-g2-ultra
	NANO_G2_ULTRA = 18;
	// LoRAType device: https://loratype.org/
	LORA_TYPE = 19;
	// wiphone https://www.wiphone.io/
	WIPHONE = 20;
	// WIO Tracker WM1110 family from Seeed Studio. Includes wio-1110-tracker and wio-1110-sdk
	WIO_WM1110 = 21;
	// RAK2560 Solar base station based on RAK4630
	RAK2560 = 22;
	// Heltec HRU-3601: https://heltec.org/project/hru-3601/
	HELTEC_HRU_3601 = 23;
	// Heltec Wireless Bridge
	HELTEC_WIRELESS_BRIDGE = 24;
	// B&Q Consulting Station Edition G1: https://uniteng.com/wiki/doku.php?id=meshtastic:station
	STATION_G1 = 25;
	// RAK11310 (RP2040 + SX1262)
	RAK11310 = 26;
	// Makerfabs SenseLoRA Receiver (RP2040 + RFM96)
	SENSELORA_RP2040 = 27;
	// Makerfabs SenseLoRA Industrial Monitor (ESP32-S3 + RFM96)
	SENSELORA_S3 = 28;
	// Canary Radio Company - CanaryOne: https://canaryradio.io/products/canaryone
	CANARYONE = 29;
	// Waveshare RP2040 LoRa - https://www.waveshare.com/rp2040-lora.htm
	RP2040_LORA = 30;
	// B&Q Consulting Station G2: https://wiki.uniteng.com/en/meshtastic/station-g2
	STATION_G2 = 31;
	// ---------------------------------------------------------------------------
	// Less common/prototype boards listed here (needs one more byte over the air)
	// ---------------------------------------------------------------------------
	LORA_RELAY_V1 = 32;
	// TODO: REPLACE
	NRF52840DK = 33;
	// TODO: REPLACE
	PPR = 34;
	// TODO: REPLACE
	GENIEBLOCKS = 35;
	// TODO: REPLACE
	NRF52_UNKNOWN = 36;
	// TODO: REPLACE
	PORTDUINO = 37;
	// The simulator built into the android app
	ANDROID_SIM = 38;
	// Custom DIY device based on @NanoVHF schematics: https://github.com/NanoVHF/Meshtastic-DIY/tree/main/Schematics
	DIY_V1 = 39;
	// nRF52840 Dongle : https://www.nordicsemi.com/Products/Development-hardware/nrf52840-dongle/
	NRF52840_PCA10059 = 40;
	// Custom Disaster Radio esp32 v3 device https://github.com/sudomesh/disaster-radio/tree/master/hardware/board_esp32_v3
	DR_DEV = 41;
	// M5 esp32 based MCU modules with enclosure, TFT and LORA Shields. All Variants (Basic, Core, Fire, Core2, CoreS3, Paper) https://m5stack.com/
	M5STACK = 42;
	// New Heltec LoRA32 with ESP32-S3 CPU
	HELTEC_V3 = 43;
	// New Heltec Wireless Stick Lite with ESP32-S3 CPU
	HELTEC_WSL_V3 = 44;
	// New BETAFPV ELRS Micro TX Module 2.4G with ESP32 CPU
	BETAFPV_2400_TX = 45;
	// BetaFPV ExpressLRS "Nano" TX Module 900MHz with ESP32 CPU
	BETAFPV_900_NANO_TX = 46;
	// Raspberry Pi Pico (W) with Waveshare SX1262 LoRa Node Module
	RPI_PICO = 47;
	// Heltec Wireless Tracker with ESP32-S3 CPU, built-in GPS, and TFT
	// Newer V1.1, version is written on the PCB near the display.
	HELTEC_WIRELESS_TRACKER = 48;
	// Heltec Wireless Paper with ESP32-S3 CPU and E-Ink display
	HELTEC_WIRELESS_PAPER = 49;
	// LilyGo T-Deck with ESP32-S3 CPU, Keyboard and IPS display
	T_DECK = 50;
	// LilyGo T-Watch S3 with ESP32-S3 CPU and IPS display
	T_WATCH_S3 = 51;
	// Bobricius Picomputer with ESP32-S3 CPU, Keyboard and IPS display
	PICOMPUTER_S3 = 52;
	// Heltec HT-CT62 with ESP32-C3 CPU and SX1262 LoRa
	HELTEC_HT62 = 53;
	// EBYTE SPI LoRa module and ESP32-S3
	EBYTE_ESP32_S3 = 54;
	// Waveshare ESP32-S3-PICO with PICO LoRa HAT and 2.9inch e-Ink
	ESP32_S3_PICO = 55;
	// CircuitMess Chatter 2 LLCC68 Lora Module and ESP32 Wroom
	// Lora module can be swapped out for a Heltec RA-62 which is "almost" pin compatible
	// with one cut and one jumper Meshtastic works
	CHATTER_2 = 56;
	// Heltec Wireless Paper, With ESP32-S3 CPU and E-Ink display
	// Older "V1.0" Variant, has no "version sticker"
	// E-Ink model is DEPG0213BNS800
	// Tab on the screen protector is RED
	// Flex connector marking is FPC-7528B
	HELTEC_WIRELESS_PAPER_V1_0 = 57;
	// Heltec Wireless Tracker with ESP32-S3 CPU, built-in GPS, and TFT
	// Older "V1.0" Variant
	HELTEC_WIRELESS_TRACKER_V1_0 = 58;
	// unPhone with ESP32-S3, TFT touchscreen,  LSM6DS3TR-C accelerometer and gyroscope
	UNPHONE = 59;
	// Teledatics TD-LORAC NRF52840 based M.2 LoRA module
	// Compatible with the TD-WRLS development board
	TD_LORAC = 60;
	// CDEBYTE EoRa-S3 board using their own MM modules, clone of LILYGO T3S3
	CDEBYTE_EORA_S3 = 61;
	// TWC_MESH_V4
	// Adafruit NRF52840 feather express with SX1262, SSD1306 OLED and NEO6M GPS
	TWC_MESH_V4 = 62;
	// NRF52_PROMICRO_DIY
	// Promicro NRF52840 with SX1262/LLCC68, SSD1306 OLED and NEO6M GPS
	NRF52_PROMICRO_DIY = 63;
	// RadioMaster 900 Bandit Nano, https://www.radiomasterrc.com/products/bandit-nano-expresslrs-rf-module
	// ESP32-D0WDQ6 With SX1276/SKY66122, SSD1306 OLED and No GPS
	RADIOMASTER_900_BANDIT_NANO = 64;
	// Heltec Capsule Sensor V3 with ESP32-S3 CPU, Portable LoRa device that can replace GNSS modules or sensors
	HELTEC_CAPSULE_SENSOR_V3 = 65;
	// Heltec Vision Master T190 with ESP32-S3 CPU, and a 1.90 inch TFT display
	HELTEC_VISION_MASTER_T190 = 66;
	// Heltec Vision Master E213 with ESP32-S3 CPU, and a 2.13 inch E-Ink display
	HELTEC_VISION_MASTER_E213 = 67;
	// Heltec Vision Master E290 with ESP32-S3 CPU, and a 2.9 inch E-Ink display
	HELTEC_VISION_MASTER_E290 = 68;
	// Heltec Mesh Node T114 board with nRF52840 CPU, and a 1.14 inch TFT display, Ultimate low-power design,
	// specifically adapted for the Meshtatic project
	HELTEC_MESH_NODE_T114 = 69;
	// Sensecap Indicator from Seeed Studio. ESP32-S3 device with TFT and RP2040 coprocessor
	SENSECAP_INDICATOR = 70;
	// Seeed studio T1000-E tracker card. NRF52840 w/ LR1110 radio, GPS, button, buzzer, and sensors.
	TRACKER_T1000_E = 71;
	// RAK3172 STM32WLE5 Module (https://store.rakwireless.com/products/wisduo-lpwan-module-rak3172)
	RAK3172 = 72;
	// Seeed Studio Wio-E5 (either mini or Dev kit) using STM32WL chip.
	WIO_E5 = 73;
	// RadioMaster 900 Bandit, https://www.radiomasterrc.com/products/bandit-expresslrs-rf-module
	// SSD1306 OLED and No GPS
	RADIOMASTER_900_BANDIT = 74;
	// Minewsemi ME25LS01 (ME25LE01_V1.0). NRF52840 w/ LR1110 radio, buttons and leds and pins.
	ME25LS01_4Y10TD = 75;
	// RP2040_FEATHER_RFM95
	// Adafruit Feather RP2040 with RFM95 LoRa Radio RFM95 with SX1272, SSD1306 OLED
	// https://www.adafruit.com/product/5714
	// https://www.adafruit.com/product/326
	// https://www.adafruit.com/product/938
	//  ^^^ short A0 to switch to I2C address 0x3C
	RP2040_FEATHER_RFM95 = 76;
	// M5 esp32 based MCU modules with enclosure, TFT and LORA Shields. All Variants (Basic, Core, Fire, Core2, CoreS3, Paper) https://m5stack.com/
	M5STACK_COREBASIC = 77;
	M5STACK_CORE2 = 78;
	// Pico2 with Waveshare Hat, same as Pico
	RPI_PICO2 = 79;
	// M5 esp32 based MCU modules with enclosure, TFT and LORA Shields. All Variants (Basic, Core, Fire, Core2, CoreS3, Paper) https://m5stack.com/
	M5STACK_CORES3 = 80;
	// Seeed XIAO S3 DK
	SEEED_XIAO_S3 = 81;
	// Nordic nRF52840+Semtech SX1262 LoRa BLE Combo Module. nRF52840+SX1262 MS24SF1
	MS24SF1 = 82;
	// Lilygo TLora-C6 with the new ESP32-C6 MCU
	TLORA_C6 = 83;
	// ------------------------------------------------------------------------------------------------------------------------------------------
	// Reserved ID For developing private Ports. These will show up in live traffic sparsely, so we can use a high number. Keep it within 8 bits.
	// ------------------------------------------------------------------------------------------------------------------------------------------
	PRIVATE_HW = 255;
}

Heartbeat
Copy URL
meshtastic/mesh.proto
Copy to clipboard
A heartbeat message is sent to the node from the client to keep the connection alive. This is currently only needed to keep serial connections alive, but can be used by any PhoneAPI.

message Heartbeat {
	// This message has no fields.
}


message LocalStats {
	// How long the device has been running since the last reboot (in seconds)
	uint32 uptime_seconds = 1;
	// Utilization for the current channel, including well formed TX, RX and malformed RX (aka noise).
	float channel_utilization = 2;
	// Percent of airtime for transmission used within the last hour.
	float air_util_tx = 3;
	// Number of packets sent
	uint32 num_packets_tx = 4;
	// Number of packets received (both good and bad)
	uint32 num_packets_rx = 5;
	// Number of packets received that are malformed or violate the protocol
	uint32 num_packets_rx_bad = 6;
	// Number of nodes online (in the past 2 hours)
	uint32 num_online_nodes = 7;
	// Number of nodes total
	uint32 num_total_nodes = 8;
	// Number of received packets that were duplicates (due to multiple nodes relaying).
	// If this number is high, there are nodes in the mesh relaying packets when it's unnecessary, for example due to the ROUTER/REPEATER role.
	uint32 num_rx_dupe = 9;
	// Number of packets we transmitted that were a relay for others (not originating from ourselves).
	uint32 num_tx_relay = 10;
	// Number of times we canceled a packet to be relayed, because someone else did it before us.
	// This will always be zero for ROUTERs/REPEATERs. If this number is high, some other node(s) is/are relaying faster than you.
	uint32 num_tx_relay_canceled = 11;
}

/* MeshPacket
Copy URL
meshtastic/mesh.proto
Copy to clipboard
A packet envelope sent/received over the mesh only payload_variant is sent in the payload portion of the LORA packet. The other fields are either not sent at all, or sent in the special 16 byte LORA header.
 */
message MeshPacket {
	// The sending node number.
	// Note: Our crypto implementation uses this field as well.
	// See [crypto](/docs/overview/encryption) for details.
	fixed32 from = 1;
	// The (immediate) destination for this packet
	fixed32 to = 2;
	// (Usually) If set, this indicates the index in the secondary_channels table that this packet was sent/received on.
	// If unset, packet was on the primary channel.
	// A particular node might know only a subset of channels in use on the mesh.
	// Therefore channel_index is inherently a local concept and meaningless to send between nodes.
	// Very briefly, while sending and receiving deep inside the device Router code, this field instead
	// contains the 'channel hash' instead of the index.
	// This 'trick' is only used while the payload_variant is an 'encrypted'.
	uint32 channel = 3;
	oneof payload_variant {
		// TODO: REPLACE
		Data decoded = 4;
		// TODO: REPLACE
		bytes encrypted = 5;
	};
	// A unique ID for this packet.
	// Always 0 for no-ack packets or non broadcast packets (and therefore take zero bytes of space).
	// Otherwise a unique ID for this packet, useful for flooding algorithms.
	// ID only needs to be unique on a _per sender_ basis, and it only
	// needs to be unique for a few minutes (long enough to last for the length of
	// any ACK or the completion of a mesh broadcast flood).
	// Note: Our crypto implementation uses this id as well.
	// See [crypto](/docs/overview/encryption) for details.
	fixed32 id = 6;
	// The time this message was received by the esp32 (secs since 1970).
	// Note: this field is _never_ sent on the radio link itself (to save space) Times
	// are typically not sent over the mesh, but they will be added to any Packet
	// (chain of SubPacket) sent to the phone (so the phone can know exact time of reception)
	fixed32 rx_time = 7;
	// *Never* sent over the radio links.
	// Set during reception to indicate the SNR of this packet.
	// Used to collect statistics on current link quality.
	float rx_snr = 8;
	// If unset treated as zero (no forwarding, send to adjacent nodes only)
	// if 1, allow hopping through one node, etc...
	// For our usecase real world topologies probably have a max of about 3.
	// This field is normally placed into a few of bits in the header.
	uint32 hop_limit = 9;
	// This packet is being sent as a reliable message, we would prefer it to arrive at the destination.
	// We would like to receive a ack packet in response.
	// Broadcasts messages treat this flag specially: Since acks for broadcasts would
	// rapidly flood the channel, the normal ack behavior is suppressed.
	// Instead, the original sender listens to see if at least one node is rebroadcasting this packet (because naive flooding algorithm).
	// If it hears that the odds (given typical LoRa topologies) the odds are very high that every node should eventually receive the message.
	// So FloodingRouter.cpp generates an implicit ack which is delivered to the original sender.
	// If after some time we don't hear anyone rebroadcast our packet, we will timeout and retransmit, using the regular resend logic.
	// Note: This flag is normally sent in a flag bit in the header when sent over the wire
	bool want_ack = 10;
	// The priority of this message for sending.
	// See MeshPacket.Priority description for more details.
	MeshPacket.Priority priority = 11;
	// rssi of received packet. Only sent to phone for dispay purposes.
	int32 rx_rssi = 12;
	// Describe if this message is delayed
	MeshPacket.Delayed delayed = 13 [deprecated = true];
	// Describes whether this packet passed via MQTT somewhere along the path it currently took.
	bool via_mqtt = 14;
	// Hop limit with which the original packet started. Sent via LoRa using three bits in the unencrypted header.
	// When receiving a packet, the difference between hop_start and hop_limit gives how many hops it traveled.
	uint32 hop_start = 15;
	// Records the public key the packet was encrypted with, if applicable.
	bytes public_key = 16;
	// Indicates whether the packet was en/decrypted using PKI
	bool pki_encrypted = 17;
}

/* MeshPacket.Priority
Copy URL
meshtastic/mesh.proto
Copy to clipboard
The priority of this message for sending. Higher priorities are sent first (when managing the transmit queue). This field is never sent over the air, it is only used internally inside of a local device node. API clients (either on the local node or connected directly to the node) can set this parameter if necessary. (values must be <= 127 to keep protobuf field to one byte in size. Detailed background on this field: I noticed a funny side effect of lora being so slow: Usually when making a protocol there isn’t much need to use message priority to change the order of transmission (because interfaces are fairly fast). But for lora where packets can take a few seconds each, it is very important to make sure that critical packets are sent ASAP. In the case of meshtastic that means we want to send protocol acks as soon as possible (to prevent unneeded retransmissions), we want routing messages to be sent next, then messages marked as reliable and finally 'background' packets like periodic position updates. So I bit the bullet and implemented a new (internal - not sent over the air) field in MeshPacket called 'priority'. And the transmission queue in the router object is now a priority queue.
 */
enum Priority {
	// Treated as Priority.DEFAULT
	UNSET = 0;
	// TODO: REPLACE
	MIN = 1;
	// Background position updates are sent with very low priority -
	// if the link is super congested they might not go out at all
	BACKGROUND = 10;
	// This priority is used for most messages that don't have a priority set
	DEFAULT = 64;
	// If priority is unset but the message is marked as want_ack,
	// assume it is important and use a slightly higher priority
	RELIABLE = 70;
	// If priority is unset but the packet is a response to a request, we want it to get there relatively quickly.
	// Furthermore, responses stop relaying packets directed to a node early.
	RESPONSE = 80;
	// Higher priority for specific message types (portnums) to distinguish between other reliable packets.
	HIGH = 100;
	// Ack/naks are sent with very high priority to ensure that retransmission
	// stops as soon as possible
	ACK = 120;
	// TODO: REPLACE
	MAX = 127;
}


message NodeInfo {
	// The node number
	uint32 num = 1;
	// The user info for this node
	User user = 2;
	// This position data. Note: before 1.2.14 we would also store the last time we've heard from this node in position.time, that is no longer true.
	// Position.time now indicates the last time we received a POSITION from that node.
	Position position = 3;
	// Returns the Signal-to-noise ratio (SNR) of the last received message,
	// as measured by the receiver. Return SNR of the last received message in dB
	float snr = 4;
	// Set to indicate the last time we received a packet from this node
	fixed32 last_heard = 5;
	// The latest device metrics for the node.
	DeviceMetrics device_metrics = 6;
	// local channel index we heard that node on. Only populated if its not the default channel.
	uint32 channel = 7;
	// True if we witnessed the node over MQTT instead of LoRA transport
	bool via_mqtt = 8;
	// Number of hops away from us this node is (0 if adjacent)
	optional uint32 hops_away = 9;
	// True if node is in our favorites list
	// Persists between NodeDB internal clean ups
	bool is_favorite = 10;
}
NodeInfoLite
Copy URL
meshtastic/deviceonly.proto
Copy to clipboard
message NodeInfoLite {
	// The node number
	uint32 num = 1;
	// The user info for this node
	UserLite user = 2;
	// This position data. Note: before 1.2.14 we would also store the last time we've heard from this node in position.time, that is no longer true.
	// Position.time now indicates the last time we received a POSITION from that node.
	PositionLite position = 3;
	// Returns the Signal-to-noise ratio (SNR) of the last received message,
	// as measured by the receiver. Return SNR of the last received message in dB
	float snr = 4;
	// Set to indicate the last time we received a packet from this node
	fixed32 last_heard = 5;
	// The latest device metrics for the node.
	DeviceMetrics device_metrics = 6;
	// local channel index we heard that node on. Only populated if its not the default channel.
	uint32 channel = 7;
	// True if we witnessed the node over MQTT instead of LoRA transport
	bool via_mqtt = 8;
	// Number of hops away from us this node is (0 if adjacent)
	optional uint32 hops_away = 9;
	// True if node is in our favorites list
	// Persists between NodeDB internal clean ups
	bool is_favorite = 10;
}

PortNum
Copy URL
meshtastic/portnums.proto
Copy to clipboard
For any new 'apps' that run on the device or via sister apps on phones/PCs they should pick and use a unique 'portnum' for their application. If you are making a new app using meshtastic, please send in a pull request to add your 'portnum' to this master table. PortNums should be assigned in the following range: 0-63 Core Meshtastic use, do not use for third party apps 64-127 Registered 3rd party apps, send in a pull request that adds a new entry to portnums.proto to register your application 256-511 Use one of these portnums for your private applications that you don't want to register publically All other values are reserved. Note: This was formerly a Type enum named 'typ' with the same id # We have change to this 'portnum' based scheme for specifying app handlers for particular payloads. This change is backwards compatible by treating the legacy OPAQUE/CLEAR_TEXT values identically.

enum PortNum {
	// Deprecated: do not use in new code (formerly called OPAQUE)
	// A message sent from a device outside of the mesh, in a form the mesh does not understand
	// NOTE: This must be 0, because it is documented in IMeshService.aidl to be so
	// ENCODING: binary undefined
	UNKNOWN_APP = 0;
	// A simple UTF-8 text message, which even the little micros in the mesh
	// can understand and show on their screen eventually in some circumstances
	// even signal might send messages in this form (see below)
	// ENCODING: UTF-8 Plaintext (?)
	TEXT_MESSAGE_APP = 1;
	// Reserved for built-in GPIO/example app.
	// See remote_hardware.proto/HardwareMessage for details on the message sent/received to this port number
	// ENCODING: Protobuf
	REMOTE_HARDWARE_APP = 2;
	// The built-in position messaging app.
	// Payload is a Position message.
	// ENCODING: Protobuf
	POSITION_APP = 3;
	// The built-in user info app.
	// Payload is a User message.
	// ENCODING: Protobuf
	NODEINFO_APP = 4;
	// Protocol control packets for mesh protocol use.
	// Payload is a Routing message.
	// ENCODING: Protobuf
	ROUTING_APP = 5;
	// Admin control packets.
	// Payload is a AdminMessage message.
	// ENCODING: Protobuf
	ADMIN_APP = 6;
	// Compressed TEXT_MESSAGE payloads.
	// ENCODING: UTF-8 Plaintext (?) with Unishox2 Compression
	// NOTE: The Device Firmware converts a TEXT_MESSAGE_APP to TEXT_MESSAGE_COMPRESSED_APP if the compressed
	// payload is shorter. There's no need for app developers to do this themselves. Also the firmware will decompress
	// any incoming TEXT_MESSAGE_COMPRESSED_APP payload and convert to TEXT_MESSAGE_APP.
	TEXT_MESSAGE_COMPRESSED_APP = 7;
	// Waypoint payloads.
	// Payload is a Waypoint message.
	// ENCODING: Protobuf
	WAYPOINT_APP = 8;
	// Audio Payloads.
	// Encapsulated codec2 packets. On 2.4 GHZ Bandwidths only for now
	// ENCODING: codec2 audio frames
	// NOTE: audio frames contain a 3 byte header (0xc0 0xde 0xc2) and a one byte marker for the decompressed bitrate.
	// This marker comes from the 'moduleConfig.audio.bitrate' enum minus one.
	AUDIO_APP = 9;
	// Same as Text Message but originating from Detection Sensor Module.
	// NOTE: This portnum traffic is not sent to the public MQTT starting at firmware version 2.2.9
	DETECTION_SENSOR_APP = 10;
	// Provides a 'ping' service that replies to any packet it receives.
	// Also serves as a small example module.
	// ENCODING: ASCII Plaintext
	REPLY_APP = 32;
	// Used for the python IP tunnel feature
	// ENCODING: IP Packet. Handled by the python API, firmware ignores this one and pases on.
	IP_TUNNEL_APP = 33;
	// Paxcounter lib included in the firmware
	// ENCODING: protobuf
	PAXCOUNTER_APP = 34;
	// Provides a hardware serial interface to send and receive from the Meshtastic network.
	// Connect to the RX/TX pins of a device with 38400 8N1. Packets received from the Meshtastic
	// network is forwarded to the RX pin while sending a packet to TX will go out to the Mesh network.
	// Maximum packet size of 240 bytes.
	// Module is disabled by default can be turned on by setting SERIAL_MODULE_ENABLED = 1 in SerialPlugh.cpp.
	// ENCODING: binary undefined
	SERIAL_APP = 64;
	// STORE_FORWARD_APP (Work in Progress)
	// Maintained by Jm Casler (MC Hamster) : jm@casler.org
	// ENCODING: Protobuf
	STORE_FORWARD_APP = 65;
	// Optional port for messages for the range test module.
	// ENCODING: ASCII Plaintext
	// NOTE: This portnum traffic is not sent to the public MQTT starting at firmware version 2.2.9
	RANGE_TEST_APP = 66;
	// Provides a format to send and receive telemetry data from the Meshtastic network.
	// Maintained by Charles Crossan (crossan007) : crossan007@gmail.com
	// ENCODING: Protobuf
	TELEMETRY_APP = 67;
	// Experimental tools for estimating node position without a GPS
	// Maintained by Github user a-f-G-U-C (a Meshtastic contributor)
	// Project files at https://github.com/a-f-G-U-C/Meshtastic-ZPS
	// ENCODING: arrays of int64 fields
	ZPS_APP = 68;
	// Used to let multiple instances of Linux native applications communicate
	// as if they did using their LoRa chip.
	// Maintained by GitHub user GUVWAF.
	// Project files at https://github.com/GUVWAF/Meshtasticator
	// ENCODING: Protobuf (?)
	SIMULATOR_APP = 69;
	// Provides a traceroute functionality to show the route a packet towards
	// a certain destination would take on the mesh. Contains a RouteDiscovery message as payload.
	// ENCODING: Protobuf
	TRACEROUTE_APP = 70;
	// Aggregates edge info for the network by sending out a list of each node's neighbors
	// ENCODING: Protobuf
	NEIGHBORINFO_APP = 71;
	// ATAK Plugin
	// Portnum for payloads from the official Meshtastic ATAK plugin
	ATAK_PLUGIN = 72;
	// Provides unencrypted information about a node for consumption by a map via MQTT
	MAP_REPORT_APP = 73;
	// PowerStress based monitoring support (for automated power consumption testing)
	POWERSTRESS_APP = 74;
	// Private applications should use portnums >= 256.
	// To simplify initial development and testing you can use "PRIVATE_APP"
	// in your code without needing to rebuild protobuf files (via [regen-protos.sh](https://github.com/meshtastic/firmware/blob/master/bin/regen-protos.sh))
	PRIVATE_APP = 256;
	// ATAK Forwarder Module https://github.com/paulmandal/atak-forwarder
	// ENCODING: libcotshrink
	ATAK_FORWARDER = 257;
	// Currently we limit port nums to no higher than this value
	MAX = 511;
}


message Position {
	// The new preferred location encoding, multiply by 1e-7 to get degrees
	// in floating point
	optional sfixed32 latitude_i = 1;
	// TODO: REPLACE
	optional sfixed32 longitude_i = 2;
	// In meters above MSL (but see issue #359)
	optional int32 altitude = 3;
	// This is usually not sent over the mesh (to save space), but it is sent
	// from the phone so that the local device can set its time if it is sent over
	// the mesh (because there are devices on the mesh without GPS or RTC).
	// seconds since 1970
	fixed32 time = 4;
	// TODO: REPLACE
	Position.LocSource location_source = 5;
	// TODO: REPLACE
	Position.AltSource altitude_source = 6;
	// Positional timestamp (actual timestamp of GPS solution) in integer epoch seconds
	fixed32 timestamp = 7;
	// Pos. timestamp milliseconds adjustment (rarely available or required)
	int32 timestamp_millis_adjust = 8;
	// HAE altitude in meters - can be used instead of MSL altitude
	optional sint32 altitude_hae = 9;
	// Geoidal separation in meters
	optional sint32 altitude_geoidal_separation = 10;
	// Horizontal, Vertical and Position Dilution of Precision, in 1/100 units
	// - PDOP is sufficient for most cases
	// - for higher precision scenarios, HDOP and VDOP can be used instead,
	//   in which case PDOP becomes redundant (PDOP=sqrt(HDOP^2 + VDOP^2))
	// TODO: REMOVE/INTEGRATE
	uint32 PDOP = 11;
	// TODO: REPLACE
	uint32 HDOP = 12;
	// TODO: REPLACE
	uint32 VDOP = 13;
	// GPS accuracy (a hardware specific constant) in mm
	//   multiplied with DOP to calculate positional accuracy
	// Default: "'bout three meters-ish" :)
	uint32 gps_accuracy = 14;
	// Ground speed in m/s and True North TRACK in 1/100 degrees
	// Clarification of terms:
	// - "track" is the direction of motion (measured in horizontal plane)
	// - "heading" is where the fuselage points (measured in horizontal plane)
	// - "yaw" indicates a relative rotation about the vertical axis
	// TODO: REMOVE/INTEGRATE
	optional uint32 ground_speed = 15;
	// TODO: REPLACE
	optional uint32 ground_track = 16;
	// GPS fix quality (from NMEA GxGGA statement or similar)
	uint32 fix_quality = 17;
	// GPS fix type 2D/3D (from NMEA GxGSA statement)
	uint32 fix_type = 18;
	// GPS "Satellites in View" number
	uint32 sats_in_view = 19;
	// Sensor ID - in case multiple positioning sensors are being used
	uint32 sensor_id = 20;
	// Estimated/expected time (in seconds) until next update:
	// - if we update at fixed intervals of X seconds, use X
	// - if we update at dynamic intervals (based on relative movement etc),
	//   but "AT LEAST every Y seconds", use Y
	uint32 next_update = 21;
	// A sequence number, incremented with each Position message to help
	//   detect lost updates if needed
	uint32 seq_number = 22;
	// Indicates the bits of precision set by the sending node
	uint32 precision_bits = 23;
}

enum AltSource {
	// TODO: REPLACE
	ALT_UNSET = 0;
	// TODO: REPLACE
	ALT_MANUAL = 1;
	// TODO: REPLACE
	ALT_INTERNAL = 2;
	// TODO: REPLACE
	ALT_EXTERNAL = 3;
	// TODO: REPLACE
	ALT_BAROMETRIC = 4;
}

enum LocSource {
	// TODO: REPLACE
	LOC_UNSET = 0;
	// TODO: REPLACE
	LOC_MANUAL = 1;
	// TODO: REPLACE
	LOC_INTERNAL = 2;
	// TODO: REPLACE
	LOC_EXTERNAL = 3;
}

message PositionLite {
	// The new preferred location encoding, multiply by 1e-7 to get degrees
	// in floating point
	sfixed32 latitude_i = 1;
	// TODO: REPLACE
	sfixed32 longitude_i = 2;
	// In meters above MSL (but see issue #359)
	int32 altitude = 3;
	// This is usually not sent over the mesh (to save space), but it is sent
	// from the phone so that the local device can set its RTC If it is sent over
	// the mesh (because there are devices on the mesh without GPS), it will only
	// be sent by devices which has a hardware GPS clock.
	// seconds since 1970
	fixed32 time = 4;
	// TODO: REPLACE
	Position.LocSource location_source = 5;
}

QueueStatus
Copy URL
meshtastic/mesh.proto
Copy to clipboard
message QueueStatus {
	// Last attempt to queue status, ErrorCode
	int32 res = 1;
	// Free entries in the outgoing queue
	uint32 free = 2;
	// Maximum entries in the outgoing queue
	uint32 maxlen = 3;
	// What was mesh packet id that generated this response?
	uint32 mesh_packet_id = 4;
}


/* RouteDiscovery
Copy URL
meshtastic/mesh.proto
Copy to clipboard
A message used in a traceroute */

message RouteDiscovery {
	// The list of nodenums this packet has visited so far to the destination.
	repeated fixed32 route = 1;
	// The list of SNRs (in dB, scaled by 4) in the route towards the destination.
	repeated int32 snr_towards = 2;
	// The list of nodenums the packet has visited on the way back from the destination.
	repeated fixed32 route_back = 3;
	// The list of SNRs (in dB, scaled by 4) in the route back from the destination.
	repeated int32 snr_back = 4;
}
/* Routing
Copy URL
meshtastic/mesh.proto
Copy to clipboard
A Routing control Data packet handled by the routing module */

message Routing {
	oneof variant {
		// A route request going from the requester
		RouteDiscovery route_request = 1;
		// A route reply
		RouteDiscovery route_reply = 2;
		// A failure in delivering a message (usually used for routing control messages, but might be provided
		// in addition to ack.fail_id to provide details on the type of failure).
		Routing.Error error_reason = 3;
	};
}
/* Routing.Error
Copy URL
meshtastic/mesh.proto
Copy to clipboard
A failure in delivering a message (usually used for routing control messages, but might be provided in addition to ack.fail_id to provide details on the type of failure).
 */
enum Error {
	// This message is not a failure
	NONE = 0;
	// Our node doesn't have a route to the requested destination anymore.
	NO_ROUTE = 1;
	// We received a nak while trying to forward on your behalf
	GOT_NAK = 2;
	// TODO: REPLACE
	TIMEOUT = 3;
	// No suitable interface could be found for delivering this packet
	NO_INTERFACE = 4;
	// We reached the max retransmission count (typically for naive flood routing)
	MAX_RETRANSMIT = 5;
	// No suitable channel was found for sending this packet (i.e. was requested channel index disabled?)
	NO_CHANNEL = 6;
	// The packet was too big for sending (exceeds interface MTU after encoding)
	TOO_LARGE = 7;
	// The request had want_response set, the request reached the destination node, but no service on that node wants to send a response
	// (possibly due to bad channel permissions)
	NO_RESPONSE = 8;
	// Cannot send currently because duty cycle regulations will be violated.
	DUTY_CYCLE_LIMIT = 9;
	// The application layer service on the remote node received your request, but considered your request somehow invalid
	BAD_REQUEST = 32;
	// The application layer service on the remote node received your request, but considered your request not authorized
	// (i.e you did not send the request on the required bound channel)
	NOT_AUTHORIZED = 33;
	// The client specified a PKI transport, but the node was unable to send the packet using PKI (and did not send the message at all)
	PKI_FAILED = 34;
	// The receiving node does not have a Public Key to decode with
	PKI_UNKNOWN_PUBKEY = 35;
	// Admin packet otherwise checks out, but uses a bogus or expired session key
	ADMIN_BAD_SESSION_KEY = 36;
	// Admin packet sent using PKC, but not from a public key on the admin key list
	ADMIN_PUBLIC_KEY_UNAUTHORIZED = 37;
}


message Heartbeat {
	// Period in seconds that the heartbeat is sent out that will be sent to the client
	uint32 period = 1;
	// If set, this is not the primary Store & Forward router on the mesh
	uint32 secondary = 2;
}

enum RequestResponse {
	// Unset/unused
	UNSET = 0;
	// Router is an in error state.
	ROUTER_ERROR = 1;
	// Router heartbeat
	ROUTER_HEARTBEAT = 2;
	// Router has requested the client respond. This can work as a
	// "are you there" message.
	ROUTER_PING = 3;
	// The response to a "Ping"
	ROUTER_PONG = 4;
	// Router is currently busy. Please try again later.
	ROUTER_BUSY = 5;
	// Router is responding to a request for history.
	ROUTER_HISTORY = 6;
	// Router is responding to a request for stats.
	ROUTER_STATS = 7;
	// Router sends a text message from its history that was a direct message.
	ROUTER_TEXT_DIRECT = 8;
	// Router sends a text message from its history that was a broadcast.
	ROUTER_TEXT_BROADCAST = 9;
	// Client is an in error state.
	CLIENT_ERROR = 64;
	// Client has requested a replay from the router.
	CLIENT_HISTORY = 65;
	// Client has requested stats from the router.
	CLIENT_STATS = 66;
	// Client has requested the router respond. This can work as a
	// "are you there" message.
	CLIENT_PING = 67;
	// The response to a "Ping"
	CLIENT_PONG = 68;
	// Client has requested that the router abort processing the client's request
	CLIENT_ABORT = 106;
}

/* Telemetry
Copy URL
meshtastic/telemetry.proto
Copy to clipboard
Types of Measurements the telemetry module is equipped to handle
 */
message Telemetry {
	// Seconds since 1970 - or 0 for unknown/unset
	fixed32 time = 1;
	oneof variant {
		// Key native device metrics such as battery level
		DeviceMetrics device_metrics = 2;
		// Weather station or other environmental metrics
		EnvironmentMetrics environment_metrics = 3;
		// Air quality metrics
		AirQualityMetrics air_quality_metrics = 4;
		// Power Metrics
		PowerMetrics power_metrics = 5;
		// Local device mesh statistics
		LocalStats local_stats = 6;
		// Health telemetry metrics
		HealthMetrics health_metrics = 7;
	};
}

/* ToRadio
Copy URL
meshtastic/mesh.proto
Copy to clipboard
Packets/commands to the radio will be written (reliably) to the toRadio characteristic. Once the write completes the phone can assume it is handled.
 */
message ToRadio {
	oneof payload_variant {
		// Send this packet on the mesh
		MeshPacket packet = 1;
		// Phone wants radio to send full node db to the phone, This is
		// typically the first packet sent to the radio when the phone gets a
		// bluetooth connection. The radio will respond by sending back a
		// MyNodeInfo, a owner, a radio config and a series of
		// FromRadio.node_infos, and config_complete
		// the integer you write into this field will be reported back in the
		// config_complete_id response this allows clients to never be confused by
		// a stale old partially sent config.
		uint32 want_config_id = 3;
		// Tell API server we are disconnecting now.
		// This is useful for serial links where there is no hardware/protocol based notification that the client has dropped the link.
		// (Sending this message is optional for clients)
		bool disconnect = 4;
		XModem xmodemPacket = 5;
		// MQTT Client Proxy Message (for client / phone subscribed to MQTT sending to device)
		MqttClientProxyMessage mqttClientProxyMessage = 6;
		// Heartbeat message (used to keep the device connection awake on serial)
		Heartbeat heartbeat = 7;
	};
}
/* User
Copy URL
meshtastic/mesh.proto
Copy to clipboard
Broadcast when a newly powered mesh node wants to find a node num it can use Sent from the phone over bluetooth to set the user id for the owner of this node. Also sent from nodes to each other when a new node signs on (so all clients can have this info) The algorithm is as follows: when a node starts up, it broadcasts their user and the normal flow is for all other nodes to reply with their User as well (so the new node can build its nodedb) If a node ever receives a User (not just the first broadcast) message where the sender node number equals our node number, that indicates a collision has occurred and the following steps should happen: If the receiving node (that was already in the mesh)'s macaddr is LOWER than the new User who just tried to sign in: it gets to keep its nodenum. We send a broadcast message of OUR User (we use a broadcast so that the other node can receive our message, considering we have the same id - it also serves to let observers correct their nodedb) - this case is rare so it should be okay. If any node receives a User where the macaddr is GTE than their local macaddr, they have been vetoed and should pick a new random nodenum (filtering against whatever it knows about the nodedb) and rebroadcast their User. A few nodenums are reserved and will never be requested: 0xff - broadcast 0 through 3 - for future use
 */
message User {
	// A globally unique ID string for this user.
	// In the case of Signal that would mean +16504442323, for the default macaddr derived id it would be !<8 hexidecimal bytes>.
	// Note: app developers are encouraged to also use the following standard
	// node IDs "^all" (for broadcast), "^local" (for the locally connected node)
	string id = 1;
	// A full name for this user, i.e. "Kevin Hester"
	string long_name = 2;
	// A VERY short name, ideally two characters.
	// Suitable for a tiny OLED screen
	string short_name = 3;
	// Deprecated in Meshtastic 2.1.x
	// This is the addr of the radio.
	// Not populated by the phone, but added by the esp32 when broadcasting
	bytes macaddr = 4 [deprecated = true];
	// TBEAM, HELTEC, etc...
	// Starting in 1.2.11 moved to hw_model enum in the NodeInfo object.
	// Apps will still need the string here for older builds
	// (so OTA update can find the right image), but if the enum is available it will be used instead.
	HardwareModel hw_model = 5;
	// In some regions Ham radio operators have different bandwidth limitations than others.
	// If this user is a licensed operator, set this flag.
	// Also, "long_name" should be their licence number.
	bool is_licensed = 6;
	// Indicates that the user's role in the mesh
	Config.DeviceConfig.Role role = 7;
	// The public key of the user's device.
	// This is sent out to other nodes on the mesh to allow them to compute a shared secret key.
	bytes public_key = 8;
}
/* UserLite
Copy URL
meshtastic/deviceonly.proto
Copy to clipboard */
message UserLite {
	// This is the addr of the radio.
	bytes macaddr = 1 [deprecated = true];
	// A full name for this user, i.e. "Kevin Hester"
	string long_name = 2;
	// A VERY short name, ideally two characters.
	// Suitable for a tiny OLED screen
	string short_name = 3;
	// TBEAM, HELTEC, etc...
	// Starting in 1.2.11 moved to hw_model enum in the NodeInfo object.
	// Apps will still need the string here for older builds
	// (so OTA update can find the right image), but if the enum is available it will be used instead.
	HardwareModel hw_model = 4;
	// In some regions Ham radio operators have different bandwidth limitations than others.
	// If this user is a licensed operator, set this flag.
	// Also, "long_name" should be their licence number.
	bool is_licensed = 5;
	// Indicates that the user's role in the mesh
	Config.DeviceConfig.Role role = 6;
	// The public key of the user's device.
	// This is sent out to other nodes on the mesh to allow them to compute a shared secret key.
	bytes public_key = 7;
}
/* Waypoint
Copy URL
meshtastic/mesh.proto
Copy to clipboard
Waypoint message, used to share arbitrary locations across the mesh
 */
message Waypoint {
	// Id of the waypoint
	uint32 id = 1;
	// latitude_i
	optional sfixed32 latitude_i = 2;
	// longitude_i
	optional sfixed32 longitude_i = 3;
	// Time the waypoint is to expire (epoch)
	uint32 expire = 4;
	// If greater than zero, treat the value as a nodenum only allowing them to update the waypoint.
	// If zero, the waypoint is open to be edited by any member of the mesh.
	uint32 locked_to = 5;
	// Name of the waypoint - max 30 chars
	string name = 6;
	// Description of the waypoint - max 100 chars
	string description = 7;
	// Designator icon for the waypoint in the form of a unicode emoji
	fixed32 icon = 8;
}

