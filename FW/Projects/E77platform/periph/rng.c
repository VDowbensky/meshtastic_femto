#include "rng.h"

void rng_init(void)
{
	LL_RCC_SetRNGClockSource(LL_RCC_RNG_CLKSOURCE_LSI);
  LL_AHB3_GRP1_EnableClock(LL_AHB3_GRP1_PERIPH_RNG);
  LL_RNG_Enable(RNG);
	LL_RNG_ClearFlag_SEIS(RNG);
	LL_RNG_ClearFlag_CEIS(RNG);
}

uint32_t rng_get(void)
{
	while (!LL_RNG_IsActiveFlag_DRDY(RNG));
	return LL_RNG_ReadRandData32(RNG);
}