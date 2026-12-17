#ifndef _RADIO_PROC_H_
#define _RADIO_PROC_H_

#include "radio_func.h"
#include "meshtastic.h"

#define WORK_MODE_IDLE								0
#define WORK_MODE_PACKET							1

#define WORK_MODE_TEST								4


void radio_proc(void);
void process_rx_packet(void);
void flush_rx_buffer(void);
void sendTextMessage(uint32_t dest_id,const char *message);
void sendUserInfo(uint32_t dest_id);
void sendPosition(uint32_t dest_id);


extern uint8_t work_mode;


extern volatile bool tx_request;
extern volatile uint32_t txpacketnumber;
extern bool packet_received;
extern bool crc_error;
extern bool packet_sent;
extern bool header_error;


extern volatile uint8_t workmode;


extern uint8_t opmode;
extern uint8_t prevopmode;
extern uint8_t txmode;

#endif
