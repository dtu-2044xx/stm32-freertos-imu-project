#ifndef _SERIAL_H_
#define _SERIAL_H_

#include <stdint.h>
#include <stddef.h>

typedef void* SerialHandle_t;

uint8_t serialOpen(SerialHandle_t* handle, const char* port, uint32_t baudRate);
void serialClose();
int serialRead(uint8_t* buffer, size_t bytesToRead, uint32_t timeoutMS);
uint8_t serialWrite(uint8_t* buffer, size_t bytesToWrite);
void flushBuffer();

#endif // _SERIAL_H_
