# sbg-can-interface-teensy4.0
CAN communication interface between teensy and SBG inertial sensor using  SN65HVD230 transeiver

# SBG CAN Interface – Teensy 4.0

## Overview
This project implements CAN communication between a Teensy 4.0 microcontroller and an SBG inertial navigation sensor using the SN65HVD230 CAN transceiver.

## Features

* CAN initialization and configuration
* Message reception and parsing
* Embedded debugging via serial monitor
* Automotive communication structure

## Hardware Used

* Teensy 4.0
* SN65HVD230 CAN Transceiver
* SBG Inertial Sensor
* CAN Bus

## System Architecture

Teensy 4.0 → CAN Transceiver → CAN Bus → SBG Sensor

## Pin Connections

### Teensy 4.0 ↔ SN65HVD230

| Teensy Pin          | SN65HVD230 Pin | Description           |
| ------------------- | -------------- | --------------------- |
| **3.3V**            | **VCC**        | Power (do NOT use 5V) |
| **GND**             | **GND**        | Ground                |
| **Pin 22 (CAN TX)** | **TXD**        | CAN transmit signal   |
| **Pin 23 (CAN RX)** | **RXD**        | CAN receive signal    |

### SN65HVD230 ↔ SBG Sensor

| SN65HVD230 | SBG Sensor | Description |
| ---------- | ---------- | ----------- |
| **CANH**   | **CANH**   | CAN high    |
| **CANL**   | **CANL**   | CAN low     |

## What I Learned

* CAN frame structure (ID, DLC, Data)
* Embedded communication debugging
* Real-time sensor data handling
* Automotive communication protocols

## Note

This repository contains a simplified demonstration version of the CAN interface. Proprietary system-level implementation details have been excluded.


