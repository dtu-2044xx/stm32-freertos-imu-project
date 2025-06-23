# Timeline
```mermaid
gantt
    dateformat YYYY-MM-DD
    title 30010 Project timeline
    excludes weekends

    section Buffer
    Buffer: B1, 2025-06-25, 3d

    section Sensor
    Read raw data from sensor with FIFO Interrupt: active, S1, 2025-06-17, 48h
    Adjustable sensor configuration: S2, after I5, 12h
    Gyroscope calibration: S3, after S1, 12h
   
    section Compute
    Implement Mahony: active, C2, 2025-06-18, 48h
    Change algorithm command: C3, after I5, 12h
    Initial orientation with accelerometer: C4, after C2, 12h
    
    section MCU IO
    Send data out via USB: done, I1, 2025-06-17, 12h
    Pack data: done, I3, after I1, 12h
    Receive data via USB: I2, after S1, 12h
    SpaceWire state machine: I4, after I2, 48h
    Monitor command handler: I5, after I4, 12h

    section App
    Receive data via USB:  done, A1, 2025-06-17, 12h
    Frontend and backend: active, A6, after A1, 24h
    3D rendering: active, A3, 2025-06-18, 24h
    Pack data: A7, after S1, 24h
    Send data out via USB: A2, after A7, 12h
    SpaceWire state machine: A4, after A2, 48h
    Send monitor commands: A5, after A4, 12h

    section RTOS
    Sensor task: R1, after S1, 6h
    Compute task: R2, after R1, 6h
    Pack data task: R5, after R2, 6h
    Send data task: R3, after R5, 6h
    Receive data task: R4, after R3, 6h
    Command parser task: R6, after R7, 12h
    Spacewire update: R7, after A4, 12h
    Sync tasks: after R4, 42h

    section Testing
    Unity test pipeline: T1, 2025-06-17, 12h
    Make unit tests: T2, after T1, 5d

    section Report
    Write report: W1, 2025-06-19, 4d
```

# Description

This project consists of two programs: one is running on a STM32 NUCLEO-F302R8 and the other is a regular desktop application. The former will be referred to as the MCU-App while the latter will be referred to as the Desktop-App.

## Functional requirements

### MCU-App

- [FR1] FreeRTOS must be used to schedule the software package's different tasks

- [FR2] Must have a task for periodically reading the values from a LSM9DS1 IMU

- [FR3] Must have a task for executing a sensor fusion algorithm that takes the sensor data as input and orientation data as output

- [FR4] Must use the SpaceWire exchange layer as the handshake and data transfer protocol for external communications

- [FR5] FreeRTOS must be used for thread-safe communication between the different tasks

- [FR6] Must have a task for packing outbound data using the SpaceWire character layer for byte encoding and the packet layer for the packet layout

- [FR7] Must have a task for sending/receiving data using the SpaceWire exchange layer as the handshake and data transfer protocol

- [FR8] Must be have a task for parsing incomming monitor commands and notify the relevant task for executing the command

### Desktop-APP

- [FR9] Must be able to communicate with the MCU-App using the SpaceWire character, exchange and packet layer

- [FR10] Must be able to render a 3D object on the screen

- [FR11] Must be able to use the received orientation data for orienting the 3D object

- [FR12] Must have a text input field for sending monitor commands to the MCU-App

# Diagrams

## Flowcharts

### Overall loop
```mermaid
flowchart LR

R(Read Sensor)
C(Compute data)
P(Pack data)
S(Send data)

R --> C --> P --> S --> R
```

### RTOS
```mermaid
classDiagram

%% Tasks
class ReadSensor {
    <<Task>>
}

class SensorFusionCompute {
    <<Task>>
}

class PackData {
    <<Task>>
}

class SendData {
    <<Task>>
}

class ReceiveData {
    <<Task>>
}

class CommandParser {
    <<Task>>
}

%% Queues
class SensorData {
    <<Queue>>
}

class DataToPack {
    <<Queue>>
}

class OutboundData {
    <<Queue>>
}

class InboundData {
    <<Queue>>
}

class SensorCmd {
    <<Queue>>
}

%% Data flow
ReadSensor --> SensorData
SensorData --> SensorFusionCompute
SensorFusionCompute --> DataToPack
DataToPack --> PackData
PackData --> OutboundData
OutboundData --> SendData
ReceiveData --> InboundData
InboundData --> CommandParser
CommandParser --> SensorCmd
SensorCmd --> ReadSensor
```

### Sensor task

```mermaid
flowchart TD

subgraph LSM9DS1
A(Has 1 or more sample ready)
end
subgraph Sensor task
B(Wakes up)
C(Reads all available samples)
D(Puts all samples into a queue)
E(Waits)
end

A --Sends interrupt--> B --> C --> D --> E --> B
```

### Compute task

```mermaid
flowchart TD
subgraph Compute task
A(Take sample from queue)
B(Compute orientation data)
C(Puts orientation data in a queue)

A --> B --> C --> A
end
```

### Packing task

```mermaid
flowchart TD
subgraph Packing task
A(Take outbound data from queue)
B(Pack data into SpaceWire format)
C(Puts packed data in a queue)

A --> B --> C --> A
end
```

### Sending task

```mermaid
flowchart TD
subgraph Packing task
A(Take packed data from queue)
B(Send data using SpaceWire protocol)

A --> B --> A
end
```

# Installing MSYS2 on Windows

1. Run `winget install -i MSYS2.MSYS2` in Powershell
2. Open `C:\msys64\mingw64.exe`
2. Run `pacman -Syu`
3. Run `pacman -S --needed base-devel mingw-w64-x86_64-toolchain`
4. Add `C:\msys64\usr\bin` and `C:\msys64\mingw64\bin` to PATH

## Install ZeroMQ

- `pacman -S mingw64/mingw-w64-x86_64-zeromq`

# Hardware setup

## STM32 NucleoF302R8 & LSM9DS1

|Nucleo pin      |Sensor pin|
|----------------|----------|
|GND             |GND       |
|3V3             |VDD       |
|PB8/D15/I2C1_SCL|SCL       |
|PB9/D14/I2C1_SDA|SDA       |
|PA10/D2         |INT1      |

