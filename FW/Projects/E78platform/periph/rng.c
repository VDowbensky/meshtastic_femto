#include "rng.h"

void rng_init(void)
{

}

uint32_t rng_get(void)
{
	srand(msec);
  return rand();
}