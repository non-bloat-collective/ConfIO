#ifndef CONFIO_CRC_H
#define CONFIO_CRC_H

#include <stdint.h>
#include <stddef.h>

uint32_t ConfIO_Crc32(const char*, size_t);
uint32_t ConfIO_CaseCrc32(const char*, size_t);
uint32_t ConfIO_ContCrc32(uint32_t, const char*, size_t);
uint32_t ConfIO_ContCaseCrc32(uint32_t, const char*, size_t);

#endif
