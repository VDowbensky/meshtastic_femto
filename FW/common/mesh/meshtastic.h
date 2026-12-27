#ifndef _MESHTASTIC_H_
#define _MESHTASTIC_H_

#include "bsp.h"
#include "radio_proc.h"
#include "meshtastic_pb.h"
#include "meshtastic_crypto.h"
#include "meshtastic_packet.h"
//#include "rng.h"
#include "mesh_types.h"

//Layer 0: LoRa Radio
//All data is converted into LoRa symbols which are sent to the radio for transmission. The details are described elsewhere, but it is worth noting that 
//in addition to the converted packet bytes described below, there is also a preamble sent at the start of any data packet. 
//This preamble allows receiving radios to synchronize clocks and start framing. We use a preamble length of 16, which is longer than the minimum preamble length of 8,
//to let SX126x LoRa receivers sleep for a while, which lowers power consumption.
//After the preamble comes the LoRa Physical Header, which contains information about the packet length as well as a sync word to distinguish networks. 
//For Meshtastic, it is set to 0x2B.
#define MESHTASTIC_PRE_LEN          16
#define  MESHTASTIC_SYNC_8B         0x2b
#define  MESHTASTIC_16B             0x24b4 //not sure
//Index	# of Bits	Usage
//0	3	HopLimit (see note in Layer 3)
#define HOPLIMIT_MSK            0x07
#define HOPLIMIT_POS            0x00
//3	1	WantAck
#define WANTACK_MSK             0x08
#define WANTACK_POS             3
//4	1	ViaMQTT (packet came via MQTT)
#define VIAMQTT_MSK             0x10
#define VIAMQTT_POS             4
//5	3	HopStart (original HopLimit) */
#define HOPSTART_MSK            0xe0
#define HOPSTART_POS            5


void decode_meshtastic_packet(void);
void print_meshtastic_packet(void);

void meshtastic_build_text_message(uint32_t dest_id,const char *msg);
void meshtastic_build_position_message(uint32_t dest_id,MeshPosition_t *pos);
void meshtastic_build_userinfo_message(uint32_t dest_id,MeshUserInfo_t *info);

extern MeshUserInfo_t myInfo;
extern MeshPosition_t myPosition;

#endif
