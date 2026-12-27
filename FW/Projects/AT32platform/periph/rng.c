#include "rng.h"

void rng_init(void)
{
//	LL_RCC_SetRNGClockSource(LL_RCC_RNG_CLKSOURCE_LSI);
//  LL_AHB3_GRP1_EnableClock(LL_AHB3_GRP1_PERIPH_RNG);
//  LL_RNG_Enable(RNG);
//	LL_RNG_ClearFlag_SEIS(RNG);
//	LL_RNG_ClearFlag_CEIS(RNG);
//	LL_RNG_Disable(RNG);
}

uint32_t rng_get(void)
{
//	LL_RNG_Enable(RNG);
//	while (!LL_RNG_IsActiveFlag_DRDY(RNG));
//	uint32_t rand = LL_RNG_ReadRandData32(RNG);
//	LL_RNG_Disable(RNG);
//	return rand;
	return 0xdeadbeef;
}