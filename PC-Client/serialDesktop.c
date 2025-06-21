#include "serial.h"

#include <windows.h>

SerialHandle_t serialOpen(const char* port, uint32_t baudRate){
    HANDLE hSerial = CreateFile(
        port,
        GENERIC_READ | GENERIC_WRITE,
        0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);

    if (hSerial == INVALID_HANDLE_VALUE) {
        return NULL;
    }

    DCB dcbSerialParams = {0};
    dcbSerialParams.DCBlength = sizeof(dcbSerialParams);
    if (!GetCommState(hSerial, &dcbSerialParams)) {
        CloseHandle(hSerial);
        return NULL;
    }

    dcbSerialParams.BaudRate = baudRate;
    dcbSerialParams.ByteSize = 8;
    dcbSerialParams.StopBits = ONESTOPBIT;
    dcbSerialParams.Parity = NOPARITY;
    dcbSerialParams.fDtrControl = DTR_CONTROL_DISABLE;
    dcbSerialParams.fRtsControl = RTS_CONTROL_DISABLE;

    if (!SetCommState(hSerial, &dcbSerialParams)) {
        CloseHandle(hSerial);
        return NULL;
    }

    return (SerialHandle_t) hSerial;
}

void serialClose(SerialHandle_t handle) {
    if (handle == NULL) return;
    CloseHandle((HANDLE) handle);
}

int serialRead(SerialHandle_t handle, uint8_t* buffer, size_t bytesToRead, uint32_t timeoutMS) {
    if (handle == NULL) return 1;
    COMMTIMEOUTS timeouts = {0};
    timeouts.ReadIntervalTimeout = 0;
    timeouts.ReadTotalTimeoutConstant = timeoutMS;
    timeouts.ReadTotalTimeoutMultiplier = 0;
    if (!SetCommTimeouts((HANDLE)handle, &timeouts)) {
        return -1;
    }
    DWORD bytes_read = 0;
    if (ReadFile((HANDLE) handle, buffer, bytesToRead, &bytes_read, NULL)) {
        return bytes_read;
    }
    return -1;
}

uint8_t serialWrite(SerialHandle_t handle, uint8_t* buffer, size_t bytesToWrite) {
    if (handle == NULL) return 1;

    DWORD bytesWritten = 0;
    return WriteFile((HANDLE) handle, buffer, bytesToWrite, &bytesWritten, NULL) && (bytesWritten == bytesToWrite);
}