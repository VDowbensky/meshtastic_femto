#include "rng.h"

void rng_init(void)
{

}

uint32_t rng_get(void)
{
	srand(millis);
  //int r = rand();
  return rand();
}