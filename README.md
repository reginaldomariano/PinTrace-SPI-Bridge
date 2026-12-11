# PinTrace-SPI-Bridge
USB-SPI Bridge firmware for Raspberry Pi Pico (RP2040) and STM32F103
# PinTrace USB-SPI Bridge Firmware

Companion USB-SPI bridge firmware for the **PinTrace** Android app, allowing **Raspberry Pi Pico (RP2040)** and **STM32F103 (Blue Pill)** boards to act as high-speed 3.3V BIOS/EEPROM SPI programmers via USB OTG.

## 📥 Download Ready-to-Use Binaries
Download the pre-compiled firmware from the **[Releases](../../releases/latest)** page:
* **Raspberry Pi Pico (RP2040):** `pintrace_pico_spi_bridge.uf2`
* **STM32F103C8 (Blue Pill):** `pintrace_stm32f103_spi_bridge.bin`

---

## ⚡ Quick Installation

### Raspberry Pi Pico (RP2040)
1. Download the `.uf2` file from the latest release.
2. Hold down the white **BOOTSEL** button on the Pico while plugging it into your PC or Android phone (via USB OTG).
3. Release the button: the Pico will appear as a USB mass storage drive named **`RPI-RP2`**.
4. Copy/drag the `.uf2` file into the `RPI-RP2` drive. The board will reboot automatically and is ready to use.

### STM32F103 (Blue Pill)
1. Download the `.bin` file from the latest release.
2. Flash it onto the microcontroller using **STM32CubeProgrammer** via ST-Link V2 or USB DFU.

---

## 🔌 SOIC-8 SPI Flash Pinout (25Q Series)

> ⚠️ **Voltage Warning:** Both RP2040 and STM32 operate at **3.3V**. For **1.8V** BIOS chips (e.g. *W25QxxFW/JW, MX25U, GD25LQ*), you **must** use a 1.8V level shifter/adapter to avoid permanent hardware damage.

| SPI Flash Pin (SOIC-8) | Signal | Raspberry Pi Pico (RP2040) | STM32F103 (Blue Pill) |
| :---: | :--- | :--- | :--- |
| **Pin 1** | **CS#** (Chip Select) | **GP17** *(Physical Pin 22)* | **PA4** |
| **Pin 2** | **MISO / DO** | **GP16** *(Physical Pin 21)* | **PA6** |
| **Pin 3** | **WP#** (Write Protect) | **3.3V** | **3.3V** |
| **Pin 4** | **GND** | **GND** *(e.g. Physical Pin 23)* | **GND** |
| **Pin 5** | **MOSI / DI** | **GP19** *(Physical Pin 25)* | **PA7** |
| **Pin 6** | **CLK** | **GP18** *(Physical Pin 24)* | **PA5** |
| **Pin 7** | **HOLD# / RESET#** | **3.3V** | **3.3V** |
| **Pin 8** | **VCC** | **3V3(OUT)** *(Physical Pin 36)* | **3.3V** |
