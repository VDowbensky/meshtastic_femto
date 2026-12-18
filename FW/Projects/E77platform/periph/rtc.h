#ifndef _RTC_H_
#define _RTC_H_

#include "bsp.h"

#define RTC_ASYNCH_PREDIV	((uint32_t)0x7F)
#define RTC_SYNCH_PREDIV	((uint32_t)0x00FF)

void rtc_init(void);

extern volatile uint32_t timestamp;
extern volatile uint8_t month,day,hour,min,sec;
extern volatile uint16_t year;
#endif
