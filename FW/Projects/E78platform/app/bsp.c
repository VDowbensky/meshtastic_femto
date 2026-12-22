#include "bsp.h"

#include "gpio.h"
#include "uart.h"
#include "adc.h"
#include "i2c.h"
#include "retarget.h"
#include "ssd1306.h"
#include "test.h"
#include "flash.h"
#include "beeper.h"
#include "rtc.h"
#include "adc.h"

uint32_t adc_ticks = 0;
volatile uint32_t msec;
volatile uint8_t Key = K_NONE;
bool keypress[KEY_COUNT] = {false,false,false};
int32_t key_cnt[3] = {0,0,0};
	
gpio_t* KEY_PORT[KEY_COUNT] = {K_UP_PORT,K_DOWN_PORT,K_ENTER_PORT};
const uint8_t KEY_PIN[KEY_COUNT] = {K_UP_PIN,K_DOWN_PIN,K_ENTER_PIN};

void init_power_clk(void)
{
	rcc_enable_oscillator(RCC_OSC_XO32M, true);
	rcc_set_sys_clk_source(RCC_SYS_CLK_SOURCE_XO32M);
	rcc_set_hclk_div(RCC_HCLK_DIV_1);
	rcc_set_pclk_div(RCC_PCLK0_DIV_1,RCC_PCLK1_DIV_1);
	rcc_set_systick_source(RCC_SYSTICK_SOURCE_HCLK);
	rcc_enable_peripheral_clk(RCC_PERIPHERAL_SYSCFG,true);
	//rcc_enable_peripheral_clk(RCC_PERIPHERAL_PWR, true);
	rtc_init();
	delay_init();
}

void init_peripherals(void)
{
	mygpio_init();
	rtc_init();
	myadc_init();
	RETARGET_SerialInit();
	beeper_init();
	rng_init();
}

void init_radio_specific(void)
{
	//radio_interface_init();
	delay_ms(10);
//	readconfig();
//	if(radioconfig.chip == 0xff) 
//	{
//		radio_initconfig(1262,1);
//		printf("INIT CONFIG: OK\r\n");
//	}
//	radio_init();
}

//void oled_test(void)
//{
//	delay_ms(1000);
//	TEST_MainPage();         //÷˜ΩÁ√Êœ‘ æ≤‚ ‘
//	SSD1306_Clear(0); 
//	Test_Color();            //À¢∆¡≤‚ ‘
//	SSD1306_Clear(0); 
//	Test_Rectangular();      //æÿ–ŒªÊ÷∆≤‚ ‘
//	SSD1306_Clear(0); 
//	Test_Circle();           //‘≤–ŒªÊ÷∆≤‚ ‘
//	SSD1306_Clear(0); 
//	Test_Triangle();         //»˝Ω«–ŒªÊ÷∆≤‚ ‘
//	SSD1306_Clear(0);  
//	TEST_English();          //”¢Œƒœ‘ æ≤‚ ‘
//	SSD1306_Clear(0); 
//	TEST_Number_Character(); // ˝◊÷∫Õ∑˚∫≈œ‘ æ≤‚ ‘
//	SSD1306_Clear(0); 
//	TEST_BMP();              //BMPµ•…´Õº∆¨œ‘ æ≤‚ ‘
//	SSD1306_Clear(0); 
//	TEST_Menu1();            //≤Àµ•1œ‘ æ≤‚ ‘
//	SSD1306_Clear(0); 
//	TEST_Menu2();            //≤Àµ•2œ‘ æ≤‚ ‘
//	SSD1306_Clear(0); 
//	printf("LCD test done.\r\n");
//}

void led_on(void)
{
	
}

void led_off(void)
{
	
}

void timing_irq_process(void)
{
	//timestamp
	msec++;
	adc_ticks++;
	if(adc_ticks == ADC_MS)
	{
		adc_ticks = 0;
		kickADC();
	}
	if(beeper)
	{
		beep_duration--;
		if(beep_duration == 0) beeper_off();
	}
//	if(msec % 1000 == 0)
//	{
//		timestamp++;
//		sec++;
//		if(sec == 60)
//		{
//			sec = 0;
//			min++;
//			if(min == 60)
//			{
//				hour++;
//				if(hour == 24) hour = 0;
//			}
//		}
//	}
//	rxtestartcounter--;
//	if(rxtestartcounter == 0) 
//	{
//		RxRestartFlag = true;
//		rxtestartcounter = RX_RESTART_INTERVAL;
//	}
//	enc_cnt--;
//	if(enc_cnt == 0)
//	{
//		encoder_proc();
//		enc_cnt = ENC_COUNT;
//	}
	scankeys();
}

void scankeys(void) //called every 1 ms by systick
{
	for(uint8_t i = 0; i < KEY_COUNT; i++)
	{
		if(gpio_read(KEY_PORT[i],KEY_PIN[i]) == GPIO_LEVEL_LOW)
		{
			key_cnt[i]++;
			if(key_cnt[i] >= KEY_SCAN_CNT) 
			{
				key_cnt[i] = KEY_SCAN_CNT;
				keypress[i] = true;
			}
		}
		else
		{
			key_cnt[i]--;
			if((key_cnt[i]) < 0) 
			{
				key_cnt[i] = 0;
				if(keypress[i]) 
				{
					keypress[i] = false;
					Key = i;
				}
			}
		}
	}
}

void bsp_reset_proc(void)
{
	delay_ms(100);
	NVIC_SystemReset();
}



