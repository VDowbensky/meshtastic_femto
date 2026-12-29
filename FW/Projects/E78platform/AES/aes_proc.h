#ifndef _AES_PROC_H_
#define _AES_PROC_H_

#include "bsp.h"
#include "tiny_aes.h"
#include "radio_proc.h"

void mesh_aes_block_encrypt(const uint8_t *key, int key_bits, const uint8_t in[16], uint8_t out[16]);

#endif // _AES_PROC_H_

