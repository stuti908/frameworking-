
#ifndef CRC_H
#define CRC_H

#include <stdint.h>

typedef uint16_t PTCS_U16;
typedef uint8_t PTCS_U8;
typedef uint32_t PTCS_U32;

PTCS_U16 crc16(PTCS_U8 *nData, PTCS_U32 wLength);

#endif // CRC_H
