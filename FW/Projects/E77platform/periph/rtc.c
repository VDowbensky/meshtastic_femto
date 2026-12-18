#include "rtc.h"

void TimeStampEvent_Callback(void);

volatile uint32_t timestamp;
volatile uint8_t month,day,hour,min,sec;
volatile uint16_t year;

void rtc_init(void)
{
  LL_RTC_InitTypeDef RTC_InitStruct = {0};
  LL_RTC_TimeTypeDef RTC_TimeStruct = {0};
  LL_RTC_DateTypeDef RTC_DateStruct = {0};

  if(LL_RCC_GetRTCClockSource() != LL_RCC_RTC_CLKSOURCE_LSE)
  {
    /* Update LSE configuration in Backup Domain control register */
    /* Requires to enable write access to Backup Domain if necessary */
    if (LL_PWR_IsEnabledBkUpAccess () != 1U)
    {
      /* Enable write access to Backup domain */
      LL_PWR_EnableBkUpAccess();
      while (LL_PWR_IsEnabledBkUpAccess () == 0U)
      {
      }
    }
    LL_RCC_ForceBackupDomainReset();
    LL_RCC_ReleaseBackupDomainReset();
		LL_RCC_LSE_SetDriveCapability(LL_RCC_LSEDRIVE_LOW);
    LL_RCC_LSE_Enable();
   /* Wait till LSE is ready */
    while(LL_RCC_LSE_IsReady() != 1)
    {
    }
    LL_RCC_SetRTCClockSource(LL_RCC_RTC_CLKSOURCE_LSE);
  }
  /* Peripheral clock enable */
  LL_RCC_EnableRTC();
  LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_RTCAPB);
  /** Initialize RTC and set the Time and Date
  */
  RTC_InitStruct.HourFormat = LL_RTC_HOURFORMAT_24HOUR;
  RTC_InitStruct.AsynchPrescaler = RTC_ASYNCH_PREDIV;
  RTC_InitStruct.SynchPrescaler = RTC_SYNCH_PREDIV;
  LL_RTC_Init(RTC, &RTC_InitStruct);
  LL_RTC_SetBinaryMode(RTC, LL_RTC_BINARY_MIX);
  LL_RTC_SetBinMixBCDU(RTC, LL_RTC_BINARY_MIX_BCDU_0);
  /** Initialize RTC and set the Time and Date
  */
  RTC_TimeStruct.Hours = 0x11;
  RTC_TimeStruct.Minutes = 0x59;
  RTC_TimeStruct.Seconds = 0x55;
  LL_RTC_TIME_Init(RTC, LL_RTC_FORMAT_BCD, &RTC_TimeStruct);
  RTC_DateStruct.WeekDay = LL_RTC_WEEKDAY_SATURDAY;
  RTC_DateStruct.Month = LL_RTC_MONTH_DECEMBER;
  RTC_DateStruct.Day = 0x18;
  RTC_DateStruct.Year = 0x26;
  LL_RTC_DATE_Init(RTC, LL_RTC_FORMAT_BCD, &RTC_DateStruct);
	LL_RTC_DisableWriteProtection(RTC);
  LL_RTC_EnableIT_SSRU(RTC);
	LL_RTC_EnableWriteProtection(RTC);
  /* RTC interrupt Init */
  NVIC_SetPriority(TAMP_STAMP_LSECSS_SSRU_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(),0, 0));
  NVIC_EnableIRQ(TAMP_STAMP_LSECSS_SSRU_IRQn);
}

void TAMP_STAMP_LSECSS_SSRU_IRQHandler(void)
{
//  if (LL_RTC_IsEnabledIT_TS(RTC) != 0)
//  {
//    /* Get the pending status of the TIMESTAMP Interrupt */
//    if (LL_RTC_IsActiveFlag_TS(RTC) != 0)
//    {
      TimeStampEvent_Callback();
//      LL_RTC_ClearFlag_TS(RTC);
//    }
//  }
//  /* Clear the EXTI's Flag for RTC TimeStamp and Tamper */
//  LL_EXTI_ClearFlag_0_31(LL_EXTI_LINE_13);
}

void TimeStampEvent_Callback(void)
{
  /* Note: need to convert in decimal value in using __LL_RTC_CONVERT_BCD2BIN helper macro */
  /* Display time Format : hh:mm:ss */
	hour = __LL_RTC_CONVERT_BCD2BIN(LL_RTC_TS_GetHour(RTC));
  min = __LL_RTC_CONVERT_BCD2BIN(LL_RTC_TS_GetMinute(RTC));
  sec = __LL_RTC_CONVERT_BCD2BIN(LL_RTC_TS_GetSecond(RTC));
  /* Display date Format : mm-dd */
  month = __LL_RTC_CONVERT_BCD2BIN(LL_RTC_TS_GetMonth(RTC));
  day = __LL_RTC_CONVERT_BCD2BIN(LL_RTC_TS_GetDate(RTC));
  year = 2000 + __LL_RTC_CONVERT_BCD2BIN(LL_RTC_DATE_GetYear(RTC));
}