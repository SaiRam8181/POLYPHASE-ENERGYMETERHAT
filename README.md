# RAK3172 Polyphase Energy Meter — LoRa P2P Modbus Bridge

Firmware for the **RAK3172** module (RUI3) that reads polyphase energy meter data over **Modbus RTU (RS-485)** and transmits the readings via **LoRa P2P**.

Designed to pair with the ESP32-based **polyPhaseEnergyMeter** (BL0910) Modbus slave.

---

## Features

- **Modbus RTU Master (`RAKModbusMaster`)** over `Serial1` at `9600` baud with RS-485 direction control (`PA1`).
- **LoRa P2P Transmission** using the RAK RUI3 `api.lora` interface (`865 MHz`, SF9, BW 125 kHz, CR 4/5, 22 dBm).
- **Periodic Polling** (`OTAA_PERIOD = 30000 ms`) across 3 packets covering voltage and channels 1–3 (current, power, and energy).

---

## Hardware & Pinout

| Signal | RAK3172 Pin | Notes |
| --- | --- | --- |
| Debug Serial | `Serial` | `115200` baud (`RAK_AT_MODE`) |
| Modbus UART | `Serial1` | `9600` baud |
| RS-485 TE / DE | `PA1` | `HIGH` during TX, `LOW` after `550 µs` post-transmission delay |

---

## LoRa P2P Configuration

Configured in [`RAK3172_polyphase.ino`](RAK3172_polyphase.ino):

| Parameter | Value |
| --- | --- |
| Frequency | `865.000 MHz` (`865000000` Hz) |
| Spreading Factor | `9` |
| Bandwidth | `125 kHz` |
| Coding Rate | `4/5` (`cr = 0`) |
| Preamble Length | `8` |
| TX Power | `22 dBm` |

---

## Modbus Register Map (Slave ID: `1`, Function Code: `0x03`)

Each measurement is stored as a 32-bit float across 2 consecutive 16-bit holding registers:

| Packet | Register Range | Count | Data |
| --- | --- | --- | --- |
| Packet 1 | `2 – 7` | 6 | Channel 1 (Current, Power, Energy) |
| Packet 2 | `8 – 13` | 6 | Channel 2 (Current, Power, Energy) |
| Packet 3 | `14 – 19` | 6 | Channel 3 (Current, Power, Energy) |
| Packet 3 (Voltage) | `0 – 1` | 2 | System Voltage |

---

## Dependencies

- **RAKwireless RUI3** Arduino BSP (for RAK3172)
- [`RAKModbusMaster`](RAK3172_polyphase.ino#L1) library

---

## Getting Started

1. Open `RAK3172_polyphase.ino` in the Arduino IDE with the **RAK3172** RUI3 board package selected.
2. Install the `RAKModbusMaster` library.
3. Connect the RS-485 transceiver to `Serial1` and `PA1` (`TE`).
4. Flash the firmware to the RAK3172 and open the Serial Monitor at `115200` baud to view Modbus polling and LoRa P2P transmission logs.
