# MSP430 Bare-Metal Ultrasonic Parking Sensor

## Overview

A bare-metal embedded system developed in C and MSP430 Assembly
for ultrasonic distance measurement and obstacle detection.

The system uses an HC-SR04 ultrasonic sensor connected to an
MSP430F5529 microcontroller to measure the distance to obstacles,
transmit measurement results through UART, and provide visual
warnings through distance-dependent LED blinking.

## Key Features

- Bare-metal embedded programming in C and Assembly
- Direct hardware register configuration
- Assembly-based interrupt service routines (ISRs)
- Hardware timer capture and compare functionality
- Ultrasonic echo pulse-width measurement
- Hardware-generated sensor trigger signal
- Distance calculation and sample averaging
- Distance-dependent LED blinking frequency
- UART communication with a host computer
- Interrupt-driven system architecture

## System Architecture

```mermaid
flowchart TD
    TA0[Timer A0 - Compare] --> TRIG[Trigger Signal]
    TRIG --> SENSOR[HC-SR04 Ultrasonic Sensor]
    SENSOR --> ECHO[Echo Signal]
    ECHO --> CAP[Timer A0 - Input Capture]
    CAP --> ISR[Interrupt Service Routine]
    ISR --> CALC[Distance Calculation]
    CALC --> UART[UART Communication]
    CALC --> FREQ[Frequency Calculation]
    FREQ --> TA1[Timer A1]
    TA1 --> LED[LED Warning System]
```

## Hardware Components

| Component | Purpose |
|---|---|
| MSP430F5529 | Main microcontroller |
| HC-SR04 | Ultrasonic distance measurement |
| Timer A0 Compare | Sensor trigger generation |
| Timer A0 Capture | Echo pulse-width measurement |
| Timer A1 | LED blinking frequency control |
| LED1 and LED2 | Visual obstacle proximity warning |
| UART | Distance data transmission |

## Implementation

### Ultrasonic Sensor Control

The sensor trigger signal is generated using Timer A0
compare functionality and reset/set output mode (OUTMODE_7).

### Distance Measurement

Timer A0 input capture detects the rising and falling
edges of the ultrasonic echo signal.

The measured pulse width is used to calculate the
distance to an obstacle.

### Interrupt Handling

Hardware interrupts are used for echo signal processing
and LED state updates. Assembly programming is used
for low-level interrupt handling.

### Visual Warning System

The LED blinking frequency increases as the distance
to an obstacle decreases.

Timer A1 controls LED toggling based on the calculated
distance-dependent frequency.

### UART Communication

Measured distance values are transmitted to a host
computer through the UART peripheral.

## Technical Concepts

- Bare-metal programming
- Assembly programming
- Interrupt handling
- Hardware timers
- Input capture and output compare
- Pulse-width measurement
- Memory-mapped peripheral registers
- GPIO control
- UART communication
- Hardware-software integration

## Technologies

- C
- MSP430 Assembly
- MSP430F5529
- HC-SR04
- Hardware Timers
- UART
- GPIO

## Academic Context

Developed as an academic project at the School of Electrical
Engineering, University of Belgrade, as part of the
Microprocessor Systems course.
