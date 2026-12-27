#include "bsp.h"
#include "app_cli.h"
#include "gui.h"
#include "test.h"
#include "beeper.h"
#include "rtc.h"
#include "menu.h"

#include "test.h"

int main(void)
{
	init_power_clk();
	init_peripherals();
	delay_ms(100);
	SSD1306_Init();
	SSD1306_Clear(0);
	printf("\r\nMeshtastic femtonode\r\n");
	printf("HW=%d,FW=%d.%d\r\n",HW_VERSION,FW_VERSION,FW_REVISION);
	init_radio_specific();
	led_on();
	//radio_initconfig(1262,1);
	readconfig();
	radio_init();
	delay_ms(100);
	led_off();
	cli_init();
	//oled_test();
	GUI_ShowString(0,16,"E77 FEMTONODE ",16,1);
	sprintf(strbuffer,"HW:%d",HW_VERSION);
	GUI_ShowString(0,32,strbuffer,16,1);
	sprintf(strbuffer,"FW:%d.%d",FW_VERSION,FW_REVISION);
	GUI_ShowString(0,48,strbuffer,16,1);
	while(1)
	{
		//handle_keys();
		radio_proc();
		cli_proc();
		if (Key == K_ENTER)
		{
			Key = K_NONE;
			//radio_stopscan();
			menu_proc();
		}
	}
}
