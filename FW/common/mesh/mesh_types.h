#ifndef _MESH_TYPES_H_
#define _MESH_TYPES_H_

#include "bsp.h"

// --- User / NodeInfo -----------------------------------------------------------

typedef struct
{
  char     id[16];         // e.g., "!aabbccdd"   (string, field 1)
  char     long_name[40];  // human name            (string, field 2)
  char     short_name[5];  // 3-char abbreviation   (string, field 3)
  uint16_t hw_model;       // HardwareModel enum    (varint, field 5)
  uint8_t  public_key[32]; //                        (bytes, field 8)
  uint8_t  public_key_len;
	uint8_t  macaddr[6];
	uint8_t  has_macaddr;
	bool     is_licensed;
	uint8_t  role;
	bool     is_unmessagable;
}MeshUserInfo_t;

typedef enum 
{
	MESHTASTIC_ROLE_CLIENT         = 0,
	MESHTASTIC_ROLE_CLIENT_MUTE    = 1,
	MESHTASTIC_ROLE_ROUTER         = 2,
	MESHTASTIC_ROLE_ROUTER_CLIENT  = 3, // Deprecated
	MESHTASTIC_ROLE_REPEATER       = 4, // Deprecated
	MESHTASTIC_ROLE_TRACKER        = 5,
	MESHTASTIC_ROLE_SENSOR         = 6,
	MESHTASTIC_ROLE_TAK            = 7,
	MESHTASTIC_ROLE_CLIENT_HIDDEN  = 8,
	MESHTASTIC_ROLE_LOST_AND_FOUND = 9,
	MESHTASTIC_ROLE_TAK_TRACKER    = 10,
	MESHTASTIC_ROLE_ROUTER_LATE    = 11,
	MESHTASTIC_ROLE_CLIENT_BASE    = 12
} meshtastic_role_t;


typedef struct
{
  //0x00	4 bytes	Integer	Packet Header: Destination. The destination's unique NodeID. 0xFFFFFFFF for broadcast. Little Endian.
  uint32_t destination_id; //slave_id
  //0x04	4 bytes	Integer	Packet Header: Sender. The sender's unique NodeID. Little Endian.
  uint32_t sender_id; //master_id
  //0x08	4 bytes	Integer	Packet Header: The sending node's unique packet ID for this packet. Little Endian.
  uint32_t packet_id; //packetnumber
  //0x0C	1 byte	Bits	Packet Header: Flags. 
  uint8_t flags;
  //0x0D	1 byte	Bits	Packet Header: Channel hash. Used as hint for decryption for the receiver.
  uint8_t channel_hash;
  //0x0E	1 byte	Bytes	Packet Header: Next-hop used for relaying.
  uint8_t next_hop;
  //0x0F	1 byte	Bytes	Packet Header: Relay node of the current transmission.
  uint8_t relay_node;
  //0x10	Max. 237 bytes (excl. protobuf overhead)	Bytes	Actual packet data. Unused bytes are not transmitted. */
  uint8_t payload[240]; //237 max.
}meshtastic_pkt_t;

typedef enum
{
	MESH_ROUTING_NONE                  = 0,
	MESH_ROUTING_NO_ROUTE              = 1,
	MESH_ROUTING_GOT_NAK               = 2,
	MESH_ROUTING_TIMEOUT               = 3,
	MESH_ROUTING_NO_INTERFACE          = 4,
	MESH_ROUTING_MAX_RETRANSMIT        = 5,
	MESH_ROUTING_NO_CHANNEL            = 6,
	MESH_ROUTING_TOO_LARGE             = 7,
	MESH_ROUTING_NO_RESPONSE           = 8,
	MESH_ROUTING_DUTY_CYCLE_LIMIT      = 9,
	MESH_ROUTING_BAD_REQUEST           = 32,
	MESH_ROUTING_NOT_AUTHORIZED        = 33,
	MESH_ROUTING_PKI_FAILED            = 34,
	MESH_ROUTING_PKI_UNKNOWN_PUBKEY    = 35,
	MESH_ROUTING_RATE_LIMIT_EXCEEDED   = 38,
}MeshRoutingError_t;

//////Port Numbers (portnums.pb.h) ----------------------------------------------

typedef enum
{
  PORT_UNKNOWN          				= 0,
  PORT_TEXT_MESSAGE      				= 1,
	PORT_REMOTE_HARDWARE					= 2,	
  PORT_POSITION          				= 3,
  PORT_NODEINFO          				= 4,
  PORT_ROUTING           				= 5,
  PORT_ADMIN             				= 6,
	PORT_TEXT_MESSAGE_COMPRESSED	= 7,
  PORT_WAYPOINT          				= 8,
	PORT_AUDIO										= 9,
	PORT_DETECTION_SENSOR					= 10,
	PORT_REPLY										= 32,
	PORT_IP_TUNNEL								= 33,
	PORT_PAXCOUNTER								= 34,
	// Provides a hardware serial interface to send and receive from the Meshtastic network.
	// Connect to the RX/TX pins of a device with 38400 8N1. Packets received from the Meshtastic
	// network is forwarded to the RX pin while sending a packet to TX will go out to the Mesh network.
	// Maximum packet size of 240 bytes.
	// Module is disabled by default can be turned on by setting SERIAL_MODULE_ENABLED = 1 in SerialPlugh.cpp.
	// ENCODING: binary undefined
	PORT_SERIAL 									= 64,
	PORT_STORE_FORWARD						= 65,
	PORT_RANGE_TEST								= 66,
  PORT_TELEMETRY         				= 67,
	PORT_ZPS 											= 68,
	PORT_SIMULATOR								= 69,
  PORT_TRACEROUTE        				= 70,
  PORT_NEIGHBORINFO      				= 71,
	PORT_ATAK_PLUGIN							= 72,
	PORT_MAP_REPORT								= 73,
	PORT_POWERSTRESS							= 74,
	PORT_PRIVATE									= 256,
	PORT_ATAK_FORWARDER 					= 257,
	PORT_MAX											= 511,
}MeshPortNum_t;

// --- Meshtastic Data Envelope --------------------------------------------------

/**
 * Decoded meshtastic.Data protobuf.
 * Fields: portnum(1), payload(2), want_response(3), dest(4), source(5),
 *         request_id(6), reply_id(7), emoji(8), bitfield(9)
 */
typedef struct
{
  MeshPortNum_t portnum;
  uint8_t     payload[240];     // inner payload bytes
  uint16_t    payload_len;
  bool        want_response;
  uint32_t    dest;
  uint32_t    source;
  uint32_t    request_id;
  uint32_t    bitfield;         // field 9: bit 0 = ok_to_mqtt
}MeshData_t;

bool meshDecodeData(const uint8_t *buf, uint16_t len, MeshData_t *out);
bool meshValidateData(const uint8_t *plaintext, uint16_t len);
// --- Position ------------------------------------------------------------------

typedef struct
{
  int32_t  latitude_i;      // degrees * 1e7  (sfixed32, field 1)
  int32_t  longitude_i;     // degrees * 1e7  (sfixed32, field 2)
  int32_t  altitude;        // meters          (int32, field 3)
  uint32_t time;            // Unix epoch      (fixed32, field 4)
  uint32_t altitude_hae;    // field 13 in some versions
  uint32_t precision_bits;  // field 12
}MeshPosition_t;

typedef struct PbCursor 
{
  const uint8_t *buf;
  uint16_t pos;
  uint16_t len;
}PbCursor_t;


#endif
