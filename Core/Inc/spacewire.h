#ifndef _SPACEWIRE_H_
#define _SPACEWIRE_H_

#include <stdint.h>

// Special characters, all with correct parity bit
#define FCT 0x04
#define EOP 0x0D
#define EEP 0x0E
#define ESC 0x07

// Parity byte for data characters
#define PARITY_ONE  0xFE
#define PARITY_ZERO 0xFC

// Function prototypes
uint16_t convertByteToSWDataChar(uint8_t byte);
uint8_t checkParity(uint16_t dataChar);
uint8_t countOnesInByte(uint8_t byte);

#endif /* _SPACEWIRE_H_ */
