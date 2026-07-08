#ifndef PAGE_H
#define PAGE_H

#include "./Include.h"

#define PAGE_SIZE 4096

typedef struct 
{
    uint8_t data[PAGE_SIZE];
}Page;

#endif