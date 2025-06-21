#ifndef _SERIAL_H_
#define _SERIAL_H_

#include <stdint.h>
#include <stddef.h>

typedef void* SerialHandle_t;

SerialHandle_t serialOpen(const char* port, uint32_t baudRate);
void serialClose(SerialHandle_t handle);
int serialRead(SerialHandle_t handle, uint8_t* buffer, size_t bytesToRead, uint32_t timeoutMS);
uint8_t serialWrite(SerialHandle_t handle, uint8_t* buffer, size_t bytesToWrite);

#endif // _SERIAL_H_
