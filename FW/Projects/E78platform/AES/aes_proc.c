#include "aes_proc.h"


void mesh_aes_block_encrypt(const uint8_t *key, int key_bits, const uint8_t in[16], uint8_t out[16]) 
{
	aes_init((uint8_t*)&key, key_bits,AES_ECB_MODE,NULL);
	aes_crypto((uint8_t*)&in,1,AES_ENC_MODE,out);
	aes_close();
}


