#include "sx126x_hal.h"
#include "bsp.h"


#define SX126X_BUSY_TIMEOUT  1000000UL

sx126x_hal_status_t sx126x_hal_reset(const void* context)
{
	lorac_reset();
  return SX126X_HAL_STATUS_OK;
}

sx126x_hal_status_t sx126x_hal_wait_on_busy(const void* context)
{
  uint32_t attempts = SX126X_BUSY_TIMEOUT;
	while(attempts--)
	{
		if(!(LORAC->SR & 0x100)) return SX126X_HAL_STATUS_OK;
	}
	return SX126X_HAL_STATUS_ERROR;
}

void sx126x_select(const void* context)
{
	LORAC->NSS_CR = 0;
}

void sx126x_deselect(const void* context)
{
	LORAC->NSS_CR = 1;
}

uint8_t sx126x_spi_transfer(const void* context,uint8_t b)
{
	return lorac_transfer(b);
}

void sx126x_rfsw_off(void)
{
	
}

void sx126x_rfsw_tx(void)
{
  //lorac_rfsw_tx();
	gpio_write(RFSW_CTRL_PORT, RFSW_CTRL_PIN,GPIO_LEVEL_LOW);
}

void sx126x_rfsw_rx(void)
{
  //lorac_rfsw_rx();
	gpio_write(RFSW_CTRL_PORT, RFSW_CTRL_PIN,GPIO_LEVEL_HIGH);
}

/* --- EOF ------------------------------------------------------------------ */