# dodow_sleep_aid_device

This project integrates **battery monitoring**, **audio playback from an SD card**, and an **LED breathing effect** using Arduino.  
It alerts the user when the battery is low with a buzzer, plays audio from an SD card using the `TMRpcm` library, and continuously runs a smooth LED brightness effect.



##  📌 Features
- **Battery Voltage Monitoring** with a voltage divider circuit.  
- **Low Battery Alert** via buzzer when voltage drops below 20% of safe capacity.  
- **Audio Playback** (`.wav` file) from SD card using `TMRpcm`.  
- **LED Breathing Effect** with adjustable fade-in and fade-out duration.  
- **Serial Monitor Logging** of battery voltage and system status.  



##  Hardware Requirements
- Arduino (UNO/Nano/MEGA or compatible)  
- SD Card module (with FAT32 formatted card)  
- Speaker (connected to `SpeakerPin`)  
- Buzzer (low battery warning)  
- LED (for breathing effect)  
- Voltage divider circuit for battery sensing (R1 = 100kΩ, R2 = 47kΩ)  
- Li-ion/Li-Po Battery (3.0V – 4.2V)  



##  Pin Connections
| Component       | Pin |
|-----------------|-----|
| SD Card CS      | D4  |
| Speaker         | D10 |
| Buzzer          | D9  |
| LED (PWM)       | D6  |
| Battery Voltage | A0  |

---

##  Battery Voltage Calculation
The battery voltage is measured using a **voltage divider**:

- `MAX_BATTERY_VOLTAGE = 4.2V`  
- `MIN_BATTERY_VOLTAGE = 3.0V`  
- `LOW_BATTERY_THRESHOLD ≈ 3.24V` (20% remaining)  

When voltage ≤ threshold → **buzzer ON**.  



##  Audio Playback
- Audio file must be named `test.wav` and stored in the **root directory** of the SD card.  
- Supported format: **WAV, 8-bit, 8kHz–32kHz mono** (as required by `TMRpcm`).  
- Playback starts automatically on startup.  



##  LED Breathing Effect
- LED brightness increases for **60%** of total cycle time.  
- LED brightness decreases for **40%** of total cycle time.  
- Default cycle duration = **10 seconds**.  



##  How It Works
1. Arduino initializes SD card and checks for `test.wav`.  
2. Plays audio through the speaker if file exists.  
3. Continuously monitors battery voltage.  
4. Activates buzzer when voltage is low.  
5. LED fades in and out (breathing effect) while running.  



##  Usage
1. Connect all components as per wiring.  
2. Format SD card to **FAT32** and copy `test.wav` to root.  
3. Upload code to Arduino.  
4. Open Serial Monitor (9600 baud) to view logs.  
5. Observe:
   - Audio playback on startup.  
   - LED breathing effect.  
   - Buzzer alert when battery is low.  

