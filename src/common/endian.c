#include "./endian.h"
#include <stddef.h>

/**
 * Let N = bit/8
 * Let V = integer value
 * Let B = byte array of size N
 * 
 * 
 * Encoding formula
 * Big endian:
 *      B[i] = (v >> (8*(N-1-i)))&0xFF     
 * 
 * 
 * 
 */
void encode_u16(uint8_t *destination, uint16_t value)
{
    if(destination == NULL)
    {
        return;
    }
    destination[0] = (uint8_t)((value >> 8) & 0xFF); // MSB
    destination[1] = (uint8_t)(value & 0xFF);
}

uint16_t decode_u16(const uint8_t *source)
{

    uint16_t value = ((uint16_t)source[0] << 8) | source[1];
    return value;
}

void encode_u32(uint8_t *destination, uint32_t value)
{
    if(destination == NULL)
    {
        return;
    }

    destination[0] = (uint8_t)(value >> (24))&0xFF;
    destination[1] = (uint8_t)(value >> (16))&0xFF;
    destination[2] = (uint8_t)(value >> (8))&0xFF;
    destination[3] = (uint8_t)(value >> 0)&0xFF;
}


uint32_t decode_u32(const uint8_t *source)
{

    uint32_t value;

    value = ((uint32_t)source[0]<<24)|
            ((uint32_t)source[1]<<16)|
            ((uint32_t)source[2]<<8)|
            ((uint32_t)source[3]<<0);

    return value;
}

void encode_u64(uint8_t *destination, uint64_t value)
{
    if(destination == NULL)
    {
        return;
    }

    destination[0] = (uint8_t)(value >> (56))&0xFF;
    destination[1] = (uint8_t)(value >> (48))&0xFF;
    destination[2] = (uint8_t)(value >> (40))&0xFF;
    destination[3] = (uint8_t)(value >> (32))&0xFF;
    destination[4] = (uint8_t)(value >> (24))&0xFF;
    destination[5] = (uint8_t)(value >> (16))&0xFF;
    destination[6] = (uint8_t)(value >> (8))&0xFF;
    destination[7] = (uint8_t)(value >> 0)&0xFF;
}


uint64_t decode_u64(const uint8_t *source)
{

    uint64_t value;

    value = ((uint64_t)source[0]<<56)|
            ((uint64_t)source[1]<<48)|
            ((uint64_t)source[2]<<40)|
            ((uint64_t)source[3]<<32)|
            ((uint64_t)source[4]<<24)|
            ((uint64_t)source[5]<<16)|
            ((uint64_t)source[6]<<8)|
            ((uint64_t)source[7]<<0);

    return value;
}