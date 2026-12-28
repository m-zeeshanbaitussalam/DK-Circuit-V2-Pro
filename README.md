# DK-Circuit-V2-Pro

<p align="center"><img src="assets/social_preview.png" alt="DK-Circuit-V2-Pro banner" width="100%" /></p>

[![CI](https://github.com/m-zeeshanbaitussalam/DK-Circuit-V2-Pro/actions/workflows/ci.yml/badge.svg)](https://github.com/m-zeeshanbaitussalam/DK-Circuit-V2-Pro/actions/workflows/ci.yml)
[![Live Guide](https://img.shields.io/badge/Live%20Guide-GitHub%20Pages-0ea5e9)](https://m-zeeshanbaitussalam.github.io/DK-Circuit-V2-Pro/)
[![2-Layer FR4](https://img.shields.io/badge/PCB-2--Layer%201.6mm%20FR4-4ade80)](gerbers/)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)

**Custom 2-layer robotics PCB (`DK Circuit V2 Pro`)** built around an **Arduino Nano (ATmega328P)**, **TB6612FNG dual H-bridge**, and **Pololu QTR-8A 8-channel analog reflectance array** — shipped with a complete **Proteus CADCAM Gerber manufacturing pack**, **`.pdsprj` project file**, **calibrated PID firmware**, and a **live interactive build guide**.

**Live Interactive Blueprint & Build Guide:** https://m-zeeshanbaitussalam.github.io/DK-Circuit-V2-Pro/

---

## Hardware Pinout (`firmware/LineFollower_QTR8A_PID.ino`)
| Subsystem | Signal | Arduino Nano Pin | Notes |
|---|---|---|---|
| **Motor A (Left)** | `PWMA` / `AIN1` / `AIN2` | `D5` / `D4` / `D7` | TB6612FNG PWM + direction |
| **Motor B (Right)** | `PWMB` / `BIN1` / `BIN2` | `D6` / `D9` / `D10` | TB6612FNG PWM + direction |
| **Driver Enable** | `STBY` | `D8` | `HIGH` = enable TB6612FNG |
| **QTR-8A Array** | IR Sensors `0–7` | `A0`–`A7` | Weighted position `0–7000` (`3500` center) |
| **User Interface** | Button / Buzzer / LED | `D2` / `D11` / `D13` | `D2` active-LOW internal pull-up; `D11` active buzzer |

## Firmware Default PID Parameters
- **Target:** Arduino Nano (`ATmega328P`), black-line detection on white surface (`1000 - calibrated` — invert for white-on-black tracks)
- **Speed Limits:** `BASE_SPEED = 180`, `MAX_SPEED = 255`
- **Default Gains:** `Kp = 0.045`, `Ki = 0.0001`, `Kd = 0.35` (calibrate per chassis/track)

### Flashing
1. Open `firmware/LineFollower_QTR8A_PID.ino` in **Arduino IDE** (select **Arduino Nano → ATmega328P**).
2. Upload over USB, press the `D2` tactile button to run auto-calibration across the line, then tune `Kp` / `Kd` / `BASE_SPEED` as needed.

---

## Manufacturing Pack (`gerbers/` — Proteus X2, Metric 4.3)
| Layer / File | Filename |
|---|---|
| Top / Bottom Copper | `Update DK Circuit - CADCAM Top Copper.GBR`, `... Bottom Copper.GBR` |
| Top / Bottom Solder Mask | `... Top Solder Resist.GBR`, `... Bottom Solder Resist.GBR` |
| Top Silkscreen / Assembly | `... Top Silk Screen.GBR`, `... Top Assembly.GBR` |
| Board Outline | `... Mechanical 1.GBR` |
| Plated Drill (`1–16`) | `... Drill TOP-BOT Plated.GBR` |
| IPC Netlist & Notes | `... Netlist.IPC`, `... READ-ME.TXT` |

*(Stackup from Proteus tool header: `0.01 mm` Top Solder Resist · `0.018 mm` Top Copper · `1.55 mm` FR4 core. Zip the `gerbers/` folder directly for JLCPCB/PCBWay fabrication.)*

## Repository Layout
```text
docs/index.html                     # Live interactive blueprint & wiring guide
gerbers/                            # 10-file Proteus X2 manufacturing pack (Gerber, drill, IPC)
pcb/DK_Circuit_V2_Pro.pdsprj        # Proteus schematic & PCB layout source
firmware/LineFollower_QTR8A_PID.ino # Calibrated QTR-8A PID line-follower firmware
tests/test_repo.py                  # Automated repository hygiene checks
```

## Author & License
Authored by **Muhammad Zeeshan** ([GitHub](https://github.com/m-zeeshanbaitussalam)) · [MIT License](LICENSE)
