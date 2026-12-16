#include "menu.h"
#include "gui.h"
//#include "beeper.h"
#include "radio.h"
#include "flash.h"
#include "app_cli.h"

#define BLANK_STRING_16		("                ")

void Generic_Write(const char* Text);
void cls(void);
void clear_line16(uint8_t pos);

void menu_display(Menu_Item_t* menu,uint8_t mode);
void menu_exit(void);

void menu_proc(void)
{
	uint8_t key_tmp;
	//create menu
	menu_init();
	while(menu_mode)
	{
		if (Key != K_NONE)
		{
			key_tmp = Key;
			Key = K_NONE;
			switch(key_tmp)
			{
				case K_LEFT:
				if(CurrentMenuItem->Previous != &NULL_MENU)
				{
					//beep(3000,50);
					menu_display(CurrentMenuItem,1);
					Menu_Navigate(MENU_PREVIOUS);
				}
				break;
			
				case K_RIGHT:
				if(CurrentMenuItem->Next != &NULL_MENU)
				{				
					//beep(3000,50);
					menu_display(CurrentMenuItem,1);
					Menu_Navigate(MENU_NEXT);
				}
				break;
			
				case K_ENTER:
				//beep(3000,100);
				Menu_EnterCurrentItem();
				break;
			
				default:
				break;
			}
		} 
		cli_proc();
	}
}

// Menus function
void display_main_menu(void);
void send_packet(void);
void send_burst(void);
void scan_mode(void);
void jam_mode(void);
void menu_pkt(void);
void settings_enter(void);


	
bool menu_mode = false;
uint8_t temp_key = K_NONE;
	
// Menus  Name 							| Next 							| Prev 									| Parent 						| Child 				| SelectFunction | EnterFunction 						| Text
MENU_ITEM(m_sendpacket,		 	m_settings,			 		NULL_MENU,							NULL_MENU, 					NULL_MENU,			NULL,							send_packet,						"\1 Send 1 packet  ");
MENU_ITEM(m_settings,		 		m_exit,							m_sendpacket,						NULL_MENU, 					m_pktsettings,	NULL, 						settings_enter,					"\2 Settings       ");
MENU_ITEM(m_exit,				 		NULL_MENU,					m_settings,  						NULL_MENU, 					NULL_MENU, 			NULL, 						menu_pkt, 							"\3 Return to pkt mode");

void menu_init(void)
{
	Menu_SetGenericWriteCallback(Generic_Write);
	display_main_menu();
	Menu_Navigate(&m_sendpacket);
	menu_mode = true;
}

void display_main_menu(void)
{
	cls();
	menu_display(&m_sendpacket,0);
	menu_display(&m_settings,1);
	menu_display(&m_exit,1);
}

void menu_exit(void)
{
	//cls();
	menu_mode = false;
}

//send one packet
void send_packet(void)
{
	//send packet and return
	cls();
	GUI_ShowString(0,0,"SEND 1 PACKET   ",16,1);
	tx_request = true;
	menu_exit();
}

void menu_pkt(void)
{
	led_off();
	workmode = WORK_MODE_PACKET;
	cls();
	GUI_ShowString(0,0,"PACKET MODE     ",16,1);
	menu_exit();
}

//Settings
void settings_enter(void);
void display_settings(void);
void settings_pkt(void);
void settings_other(void);
void settings_save(void);
void save_and_reset(void);
void settings_exit(void);
// Menus  Name 							| Next 							| Prev 									| Parent 						| Child 				| SelectFunction | EnterFunction 						| Text
MENU_ITEM(m_pktsettings,	 	m_othersettings,		NULL_MENU,							NULL_MENU,					m_pktfreq,			NULL,							settings_pkt,						"\1 Packet settings");
MENU_ITEM(m_othersettings, 	m_save_settings,		m_pktsettings,					NULL_MENU,					m_own_id,				NULL,							settings_other,					"\2 Other settings ");
MENU_ITEM(m_save_settings,	m_save_reset,				m_othersettings,				m_sendpacket,				NULL_MENU, 			NULL, 						settings_save,					"\3 Save settings  ");
MENU_ITEM(m_save_reset,			m_exit_settings,		m_save_settings,				NULL_MENU,					NULL_MENU, 			NULL, 						save_and_reset,					"\4 Save and reset");
MENU_ITEM(m_exit_settings,	NULL_MENU,					m_save_reset,						m_sendpacket,				NULL_MENU, 			NULL, 						settings_exit,					"\5 Exit w/o saving");

void settings_enter(void)
{
	Menu_Navigate(MENU_CHILD);
	display_settings();
}

void display_settings(void)
{
	cls();
	menu_display(&m_pktsettings,0);
	menu_display(&m_othersettings,1);
	menu_display(&m_save_settings,1);
	menu_display(&m_save_reset,1);
	menu_display(&m_exit_settings,1);
}

//Packet settings
//Frequency, BW,SF,LDRO,pkt.format,sync... Add CRC!!!
void display_pkt_settings(void);
void pkt_freq_set(void);
void pkt_bw_set(void);
void pkt_sf_set(void);
void pkt_cr_set(void);
void pkt_ldro_set(void);
void pkt_sync_set(void);
void pkt_exit(void);

void display_pkt_freq(uint32_t freq);
void display_pkt_bw(uint32_t bw);
void display_pkt_sf(uint8_t sf);
void display_pkt_cr(uint8_t cr);
void display_pkt_ldro(uint8_t ldro);
void display_pkt_sync(uint8_t sync);

// Menus  Name 							| Next 							| Prev 									| Parent 						| Child 				| SelectFunction | EnterFunction 						| Text
MENU_ITEM(m_pktfreq,	 			m_pktbw,						NULL_MENU,							m_pktfreq,					NULL_MENU,			NULL,							pkt_freq_set,						"\1 Frequency");
MENU_ITEM(m_pktbw,				 	m_pktsf,			 			m_pktfreq,							m_pktfreq,					NULL_MENU,			NULL,							pkt_bw_set,							"\2 BW");
MENU_ITEM(m_pktsf,	 				m_pktcr,						m_pktbw,								m_pktfreq,					NULL_MENU,			NULL,							pkt_sf_set,		 					"\3 SF");
MENU_ITEM(m_pktcr,	 				m_pktldro,					m_pktsf,								m_pktfreq,					NULL_MENU,			NULL,							pkt_cr_set,		 					"\4 CR");
MENU_ITEM(m_pktldro, 				m_pktsync,					m_pktcr,								m_pktfreq,					NULL_MENU,			NULL,							pkt_ldro_set,						"\5 LDRO ");
MENU_ITEM(m_pktsync,				m_pktexit,					m_pktldro,	 						m_pktfreq,					NULL_MENU, 			NULL, 						pkt_sync_set,						"\6 Sync word       ");
MENU_ITEM(m_pktexit,				NULL_MENU,					m_pktsync,							m_pktsettings,			NULL_MENU, 			NULL, 						pkt_exit,								"\7 Exit            ");

void settings_pkt(void)
{
	Menu_Navigate(MENU_CHILD);
	display_pkt_settings();
}

void display_pkt_settings(void)
{
	cls();
	menu_display(&m_pktfreq,0);
	menu_display(&m_pktbw,1);
	menu_display(&m_pktsf,1);
	menu_display(&m_pktcr,1);
	menu_display(&m_pktldro,1);
	menu_display(&m_pktsync,1);
	menu_display(&m_pktexit,1);
}

void pkt_freq_set(void)
{
	uint32_t freq = radioconfig.freq/1000;
	cls();
	display_pkt_freq(freq);
	while(1)
	{
		scankey();
		temp_key = Key;
		Key = K_NONE;
		if(temp_key == K_RIGHT)
		{
			freq += 25; //temporary
			display_pkt_freq(freq);
		}
		else if(temp_key == K_LEFT)
		{
			freq -= 25;
			display_pkt_freq(freq);
		}
		else if(temp_key == K_ENTER) break;
	}
	radioconfig.freq = freq * 1000;
	Menu_Navigate(MENU_PARENT);
	display_pkt_settings();
}

void display_pkt_freq(uint32_t freq)
{
	clear_line16(32);
	sprintf(strbuffer,"FREQ:%dkHz",freq);
	GUI_ShowString(0,32,strbuffer,16,1);
}

void pkt_bw_set(void)
{
	int8_t bw_index;
	uint16_t bw_val[10]= {7,10,15,20,31,41,62,125,250,500};
	uint32_t bw_khz = radioconfig.bw;
	if(bw_khz <= 8) bw_index = 0;
	else if(bw_khz <= 11) bw_index = 1;
	else if(bw_khz <= 16) bw_index = 2;
	else if(bw_khz <= 21) bw_index = 3;
	else if(bw_khz <= 32) bw_index = 4;
	else if(bw_khz <= 42) bw_index = 5;
	else if(bw_khz <= 63) bw_index = 6;
	else if(bw_khz <= 125) bw_index = 7;
	else if(bw_khz <= 250) bw_index = 8;
	else bw_index = 9;
	cls();
	display_pkt_bw(bw_khz);
	while(1)
	{
		scankey();
		temp_key = Key;
		Key = K_NONE;
		if(temp_key == K_RIGHT)
		{
			bw_index++;
			if(bw_index > 9) bw_index = 9;
			display_pkt_bw(bw_val[bw_index]);
		}
		else if(temp_key == K_LEFT)
		{
			bw_index--;
			if(bw_index < 0) bw_index = 0;
			display_pkt_bw(bw_val[bw_index]);
		}
		else if(temp_key == K_ENTER) break;
	}
	radioconfig.bw = bw_val[bw_index];
	Menu_Navigate(MENU_PARENT);
	display_pkt_settings();
}

void display_pkt_bw(uint32_t bw)
{
	clear_line16(32);
	sprintf(strbuffer,"BW:%dkHz",bw);
	GUI_ShowString(0,32,strbuffer,16,1);
}

void pkt_sf_set(void)
{
	uint8_t sf = radioconfig.sf;
	cls();
	display_pkt_sf(sf);
	while(1)
	{
		scankey();
		temp_key = Key;
		Key = K_NONE;
		if(temp_key == K_RIGHT)
		{
			sf++;
			if(sf > 12) sf = 12;
			display_pkt_sf(sf);
		}
		else if(temp_key == K_LEFT)
		{
			sf--;
			if(sf < 6) sf = 6;
			display_pkt_sf(sf);
		}
		else if(temp_key == K_ENTER) break;
	}
	radioconfig.sf = sf;
	Menu_Navigate(MENU_PARENT);
	display_pkt_settings();
}

void display_pkt_sf(uint8_t sf)
{
	clear_line16(32);
	sprintf(strbuffer,"SF:%d",sf);
	GUI_ShowString(0,32,strbuffer,16,1);
}

void pkt_cr_set(void)
{
	int8_t cr = radioconfig.cr;
	cls();
	display_pkt_cr(cr);
	while(1)
	{
		scankey();
		temp_key = Key;
		Key = K_NONE;
		if(temp_key == K_RIGHT)
		{
			cr++;
			if(cr > 4) cr = 4;
			display_pkt_cr(cr);
		}
		else if(temp_key == K_LEFT)
		{
			cr--;
			if(cr < 0) cr = 0;
			display_pkt_cr(cr);
		}
		else if(temp_key == K_ENTER) break;
	}
	radioconfig.cr = cr;
	Menu_Navigate(MENU_PARENT);
	display_pkt_settings();
}

void display_pkt_cr(uint8_t cr)
{
	clear_line16(32);
	switch(cr)
	{
		case 0:
		GUI_ShowString(0,32,"CR: OFF",16,1);
		break;
		
		case 1:
		GUI_ShowString(0,32,"CR: 4/5",16,1);
		break;
		
		case 2:
		GUI_ShowString(0,32,"CR: 4/6",16,1);
		break;
		
		case 3:
		GUI_ShowString(0,32,"CR: 4/7",16,1);
		break;
		
		case 4:
		GUI_ShowString(0,32,"CR: 4/8",16,1);
		break;
		
		default:
		GUI_ShowString(0,32,"CR: INVALID",16,1);
		break;
	}
}

void pkt_ldro_set(void)
{
	int8_t ldro = radioconfig.ldropt;
	cls();
	display_pkt_ldro(ldro);
	while(1)
	{
		scankey();
		temp_key = Key;
		Key = K_NONE;
		if(temp_key == K_RIGHT)
		{
			ldro++; 
			if(ldro > 1) ldro = 1;
			display_pkt_ldro(ldro);
		}
		else if(temp_key == K_LEFT)
		{
			ldro--;
			if(ldro < 0) ldro = 0;
			display_pkt_ldro(ldro);
		}
		else if(temp_key == K_ENTER) break;
	}
	radioconfig.ldropt = ldro;
	Menu_Navigate(MENU_PARENT);
	display_pkt_settings();
}

void display_pkt_ldro(uint8_t ldro)
{
	clear_line16(32);
	if(ldro == 0) GUI_ShowString(0,32,"LDROPT: OFF",16,1);
	else GUI_ShowString(0,32,"LDROPT: ON",16,1);
}

void pkt_sync_set(void)
{
	uint8_t sync = radioconfig.sync;
	cls();
	display_pkt_sync(sync);
	while(1)
	{
		scankey();
		temp_key = Key;
		Key = K_NONE;
		if(temp_key == K_RIGHT)
		{
			sync++; //temporary
			display_pkt_sync(sync);
		}
		else if(temp_key == K_LEFT)
		{
			sync--;
			display_pkt_sync(sync);
		}
		else if(temp_key == K_ENTER) break;
	}
	radioconfig.sync = sync;
	Menu_Navigate(MENU_PARENT);
	display_pkt_settings();
}

void display_pkt_sync(uint8_t sync)
{
	sprintf(strbuffer,"SYNC:%d",sync);
	GUI_ShowString(0,32,strbuffer,16,1);
}

void pkt_exit(void)
{
	Menu_Navigate(MENU_PARENT);
	display_settings();
}



//own id, pair id, packet count, interval, tx power
void display_other_settings(void);
void other_own_id(void);
void other_pair_id(void);
void other_pkt_cnt(void);
void other_pkt_interval(void);
void other_tx_power(void);
void other_exit(void);

void display_own_id(uint32_t id);
void display_pair_id(uint32_t id);
void display_pkt_cnt(uint32_t cnt);
void display_pkt_interval(uint32_t interval);
void display_tx_power(int8_t power);

// Menus  Name 							| Next 							| Prev 									| Parent 						| Child 				| SelectFunction | EnterFunction 						| Text
MENU_ITEM(m_own_id,		 			m_txpower,					NULL_MENU,							m_own_id,						NULL_MENU,			NULL,							other_own_id,							"\1 Own ID");
MENU_ITEM(m_txpower,				m_other_exit,				m_own_id,								m_own_id,						NULL_MENU, 			NULL, 						other_tx_power,						"\2 TX power");
MENU_ITEM(m_other_exit,			NULL_MENU,					m_txpower,							m_pktsettings,			NULL_MENU, 			NULL, 						other_exit,								"\3 Exit           ");

void settings_other(void)
{
	Menu_Navigate(MENU_CHILD);
	display_other_settings();
}

void display_other_settings(void)
{
	cls();
	menu_display(&m_own_id,0);
	menu_display(&m_txpower,1);
	menu_display(&m_other_exit,1);
}

void other_own_id(void)
{
	int32_t id = radioconfig.id;
	cls();
	display_own_id(id);
	while(1)
	{
		scankey();
		temp_key = Key;
		Key = K_NONE;
		if(temp_key == K_RIGHT)
		{
			id++;
			display_own_id(id);
		}
		else if(temp_key == K_LEFT)
		{
			id--;
			if(id < 0) id = 0;
			display_own_id(id);
		}
		else if(temp_key == K_ENTER) break;
	}
	radioconfig.id = id;
	Menu_Navigate(MENU_PARENT);
	display_other_settings();
}

void display_own_id(uint32_t id)
{
	clear_line16(32);
	sprintf(strbuffer,"OWN ID:%d",id);
	GUI_ShowString(0,32,strbuffer,16,1);
}

void other_tx_power(void)
{
	int8_t power = radioconfig.txpower;
	cls();
	display_tx_power(power);
	while(1)
	{
		scankey();
		temp_key = Key;
		Key = K_NONE;
		if(temp_key == K_RIGHT)
		{
			power++;
			if(power > 22) power = 22;
			display_tx_power(power);
		}
		else if(temp_key == K_LEFT)
		{
			power--;
			if(power < -9) power = -9;
			display_tx_power(power);
		}
		else if(temp_key == K_ENTER) break;
	}
	radioconfig.txpower = power;
	Menu_Navigate(MENU_PARENT);
	display_other_settings();
}

void display_tx_power(int8_t power)
{
	clear_line16(32);
	sprintf(strbuffer,"POWER:%d",power);
	GUI_ShowString(0,32,strbuffer,16,1);
}

void other_exit(void)
{
	Menu_Navigate(MENU_PARENT);
	display_settings();
}


void settings_save(void)
{
	writeconfig();
	menu_display(CurrentMenuItem,1);
	Menu_Navigate(MENU_PARENT);
	display_main_menu();
}

void save_and_reset(void)
{
	writeconfig();
	cls();
	GUI_ShowString(0,16,"RESET DEVICE",8,1);
	delay_ms(500);
	bsp_reset_proc();
}

void settings_exit(void)
{
	menu_display(CurrentMenuItem,1);
	Menu_Navigate(MENU_PARENT);
	display_main_menu();
}

void Generic_Write(const char* Text)
{
	if(Text)	
	{
		menu_display(CurrentMenuItem,0);
	}
}

static void Level1Item3_Enter(void)
{
	
}

void updatescreen(void)
{
	//SSD1306_Clear(0);
	if(!menu_mode)
	{
//		sprintf(strbuffer, "%02d:%02d:%02d   %.2fV",timestamp.hour,timestamp.minute,timestamp.second,Vcc);
//		GUI_ShowString(0,0,strbuffer,16,1);
	}
}

void cls(void)
{
	SSD1306_Clear(0);
}

void clear_line16(uint8_t pos)
{
	GUI_ShowString(0,pos,BLANK_STRING_16,16,1);
}

void menu_display(Menu_Item_t* menu,uint8_t mode)
{
	GUI_ShowString(0,8*(menu->Text[0]-1),(char*)menu->Text+1,8,mode);
//	
//	switch(menu->Text[0])
//	{
//		case '\1':
//		default:
//		GUI_ShowString(0,0,(char*)menu->Text+1,16,mode);
//		break;
//			
//		case '\2':
//		GUI_ShowString(0,16,(char*)menu->Text+1,16,mode);
//		break;
//			
//		case '\3':
//		GUI_ShowString(0,32,(char*)menu->Text+1,16,mode);
//		break;
//			
//		case '\4':
//		GUI_ShowString(0,48,(char*)menu->Text+1,16,mode);
//		break;
//	}
}



