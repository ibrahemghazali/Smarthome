# Smart Home Project

## Overview

This project is a Smart Home System that allows users to remotely monitor and control different rooms in their homes.

The system consists of three main components:
- **Controller:** Manages communication with smart room devices, processes sensor readings, and handles user commands.
- **GUI:** Provides an interface for monitoring room temperatures and controlling light brightness.
- **Smart Room Devices:** ESP32-based devices that communicate with the controller using the MQTTS protocol.

The system consists of four rooms:
- Room 0
- Room 1
- Kitchen
- Living Room

Each room is equipped with a temperature sensor and a controllable light.

The controller receives sensor readings from smart room devices and sends control commands based on user input from the GUI.

![overview](./images/overview.png)

## System Architecture

The system architecture consists of three main components:

### 1. Executor (GUI)
- Reads shared data from memory.
- Sends user commands to the command queue.
- Displays room temperatures and light statuses.
- Allows users to control light brightness.

### 2. Controller
- Manages communication with ESP32 devices through MQTTS.
- Receives and processes sensor readings.
- Updates shared memory with the latest room data.
- Processes commands from the command queue and forwards them to the appropriate devices.

### 3. Smart Room Devices (ESP32)
- Run FreeRTOS.
- Read temperature sensor data.
- Control room lighting.
- Receive and execute commands from the controller.
- Publish sensor readings using MQTTS.

![general_design](./images/general_design.png)

## Yocto Layers

The project uses a custom Yocto layer structure to organize system components and applications.

![yocto_layers](./images/yocto_layers.png)

### meta-SmarthomeBase

Contains the system's base configuration, including:
- Mosquitto MQTT broker configuration.
- Required project libraries and dependencies.
- Distribution feature configuration.

### meta-smarthomeapps

Contains the project's application recipes and their corresponding systemd service files, allowing applications to start automatically during system boot.