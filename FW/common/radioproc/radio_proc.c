#include "radio_proc.h"
#include "flash.h"
#include "menu.h"

volatile uint32_t txpacketnumber = 0x12345678;
volatile uint32_t pkt_timecnt;
volatile bool tx_request = false;

uint8_t opmode = 0;
uint8_t prevopmode = 0;
uint8_t txmode;

volatile uint8_t workmode;

meshtastic_pkt_t txmessage;
//meshtastic_pkt_t rxmessage;
void prepareTxPacket(void);
void printcrcerror(void);


//radio events handler
void radio_proc(void)
{
	if(workmode != WORK_MODE_TEST)
	{
		if(tx_request)
		{
			tx_request = false;
			prepareTxPacket();
			led_on();
			//display_activate();
			radio_sendpacket();
		}
		if(packet_received)
		{
			packet_received = false;
			led_on();
			process_rx_packet();
			led_off();
			radio_rx();
		}
		if(packet_sent)
		{
			packet_sent = false;
			txpacketnumber++;
			txpacketnumber ^= 0xbeefcafe;
			led_off();
			radio_rx();
		}
		if(header_error)
		{
			header_error = false;
			led_on();
			//SX126X_restart_agc();
			radio_rx();
			printf("Header error.\r\n");
			led_off();
		}
	//if(RxRestartFlag)
	//{
	//	RxRestartFlag = false;
	//	led_on();
	//	radio_rx();
	//	//SX126X_restart_agc();
	//	radio_init();
	//	printf("Restart radio.\r\n");
	//	led_off();
	//}
	}
}

void process_rx_packet(void)
{
	//process buffer
	if(crc_error) 
	{
		crc_error = false;
		printcrcerror();
		flush_rx_buffer();
	}
	else
	{
		radio_getpktstatus(&pktstatus);
		//copy packet to buffer
		radio_getpacket(radio_rxbuffer);
		decode_meshtastic_packet();
		print_meshtastic_packet();
	}
}


void prepareTxPacket(void)
{
	meshtastic_build_text_message(0xffffffff,"Ping");	
}

void printcrcerror(void)
{
  printf("FERR\r\n");
}

void sendTextMessage(uint32_t dest_id,const char *message)
{
	meshtastic_build_text_message(dest_id,message);
	led_on();
	radio_sendpacket();
}

void sendUserInfo(uint32_t dest_id)
{
	meshtastic_build_userinfo_message(dest_id,&myInfo);
	led_on();
	radio_sendpacket();
}

void sendPosition(uint32_t dest_id)
{
	meshtastic_build_position_message(dest_id,&myPosition);
	led_on();
	radio_sendpacket();
}

void flush_rx_buffer(void)
{
	memset(radio_rxbuffer,0,sizeof(radio_rxbuffer));
}



