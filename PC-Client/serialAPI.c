#include "serialAPI.h"
#include <windows.h>

static HANDLE hSerial;

uint8_t serialOpen(SerialHandle_t* handle, const char* port, uint32_t baudRate) {
    hSerial = CreateFile(
        port,
        GENERIC_READ | GENERIC_WRITE,
        0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);

    if (hSerial == INVALID_HANDLE_VALUE) {
        return 1;
    }

    DCB dcbSerialParams = {0};
    dcbSerialParams.DCBlength = sizeof(dcbSerialParams);
    if (!GetCommState(hSerial, &dcbSerialParams)) {
        CloseHandle(hSerial);
        return 2;
    }

    dcbSerialParams.BaudRate = baudRate;
    dcbSerialParams.ByteSize = 8;
    dcbSerialParams.StopBits = ONESTOPBIT;
    dcbSerialParams.Parity = NOPARITY;
    dcbSerialParams.fDtrControl = DTR_CONTROL_DISABLE;
    dcbSerialParams.fRtsControl = RTS_CONTROL_DISABLE;

    if (!SetCommState(hSerial, &dcbSerialParams)) {
        CloseHandle(hSerial);
        return 3;
    }

    return 0;
}

void serialClose() {
    if (hSerial == NULL) return;
    CloseHandle(hSerial);
}

int serialRead(uint8_t* buffer, size_t bytesToRead, uint32_t timeoutMS) {
    if (hSerial == NULL) return 1;
    COMMTIMEOUTS timeouts = {0};
    timeouts.ReadIntervalTimeout = 0;
    timeouts.ReadTotalTimeoutConstant = timeoutMS;
    timeouts.ReadTotalTimeoutMultiplier = 0;
    if (!SetCommTimeouts(hSerial, &timeouts)) {
        return -1;
    }
    DWORD bytes_read = 0;
    if (ReadFile(hSerial, buffer, bytesToRead, &bytes_read, NULL)) {
        return bytes_read;
    }
    return -1;
}

uint8_t serialWrite(uint8_t* buffer, size_t bytesToWrite) {
    if (hSerial == NULL) return 1;

    DWORD bytesWritten = 0;
    return WriteFile(hSerial, buffer, bytesToWrite, &bytesWritten, NULL) && (bytesWritten == bytesToWrite);
}

void flushBuffer() {
    PurgeComm(hSerial, PURGE_RXCLEAR | PURGE_TXCLEAR);
}