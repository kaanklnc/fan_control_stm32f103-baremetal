# fan_control_stm32f103-baremetal

Bare-metal C firmware and peripheral driver library for a closed-loop thermal PWM fan controller on the STM32F103C8T6 (ARM Cortex-M3, Blue Pill). Written directly against the STM32F103 Reference Manual (RM0008) with no ST HAL, SPL, LL, or CMSIS dependencies.

## System Block Diagram

```mermaid
flowchart LR
    subgraph Inputs["Inputs & Sensors"]
        POT["3590S Multi-Turn Pot<br/>(0 - 3.3V)"]
        BME["BME280 / BMP280<br/>(Ambient Temp)"]
        BTN["Tactile Push-Button<br/>(Mode Select)"]
        PC["PC Serial Terminal<br/>(115200 8N1 CLI)"]
    end

    subgraph MCU["STM32F103C8T6 (72 MHz HSE + PLL x9)"]
        ADC["ADC1_IN0 + DMA1_CH1<br/>(Circular 12-bit)"]
        SPI["SPI1 Master<br/>(1.125 MHz, Mode 0)"]
        EXTI["EXTI1 + NVIC<br/>(50 ms EMI Filter)"]
        UART["USART1 RXNEIE<br/>(Interrupt-Driven)"]
        CORE["TIM2 (20 Hz ISR)<br/>TIM4 (1 us Time Base)<br/>Control & Thermal Override"]
        PWM["TIM1_CH1 PWM<br/>(100 Hz, BDTR.MOE)"]
        I2C["I2C1 Master<br/>(100 kHz, Timeout + Recovery)"]
        GPIO["GPIOB / GPIOC<br/>(Status LEDs & Dir)"]
    end

    subgraph Outputs["Actuators & Display"]
        L298N["L298N H-Bridge<br/>+ DC Fan Motor"]
        LCD["LCD1602 (PCF8574)<br/>(2x16 Live Display)"]
        LEDS["PC13 Heartbeat LED<br/>PB13 Comm Health LED"]
    end

    POT -- "PA0" --> ADC
    BME <-- "PA4-PA7 (CS/SCK/MISO/MOSI)" --> SPI
    BTN -- "PB1 (Pull-Up)" --> EXTI
    PC <-- "PA9 TX / PA10 RX" --> UART

    ADC --> CORE
    SPI --> CORE
    EXTI --> CORE
    UART <--> CORE

    CORE --> PWM
    CORE --> I2C
    CORE --> GPIO

    PWM -- "PA8 (IN3 PWM)" --> L298N
    GPIO -- "PB11 (IN4 LOW)" --> L298N
    I2C <-- "PB6 SCL / PB7 SDA" --> LCD
    GPIO -- "PC13 / PB13" --> LEDS
```

## System Overview

- **Clock Tree:** Custom startup (`startup_stm32f103c8.c`), linker script (`stm32f103c8.ld`), and RCC driver configuring 8 MHz HSE + PLL x9 = 72 MHz SYSCLK (AHB 72 MHz, APB1 36 MHz, APB2 72 MHz, ADC 12 MHz, Flash 2 wait states).
- **Fan Control & Modes:** 100 Hz PWM on `TIM1_CH1` (`PA8`, `BDTR.MOE` enabled) driving an L298N H-bridge (`ENB` jumper installed, sign-magnitude PWM on `IN3`, `PB11` on `IN4` LOW) with a 120 ms 100% kick-start pulse from dead stop to overcome static friction. Boots safely in `STANDBY` and cycles modes via `PB1` (`EXTI1` falling-edge interrupt with 50 ms sustained-LOW EMI filter and 200 ms post-release lockout):
  - `STANDBY`: `0%` PWM
  - `LOW`: `15%–50%` PWM (potentiometer-controlled)
  - `HIGH`: `55%–100%` PWM (potentiometer-controlled)
- **Thermal Protection:** Ambient temperature is read from a BME280/BMP280 over `SPI1` (1.125 MHz, full-duplex, integer compensation). Exceeding the configurable threshold (default `27.0 °C`, adjustable `20–40 °C` via CLI) triggers an automatic `100%` PWM override (`MODE:OVR!`). Includes a 2 s Chip ID watchdog and soft-reset auto-recovery.
- **Potentiometer Sampling:** `ADC1_IN0` (`PA0`) in continuous conversion mode with `DMA1_Channel1` circular 16-bit transfers into SRAM (`.bss`), zero CPU polling overhead.
- **Display & Bus Recovery:** 16x2 HD44780 LCD via PCF8574 over `I2C1` (100 kHz Standard Mode) with `TIM4` 5 ms polling timeouts, `RXNE` address probing (`0x27`/`0x3F`), 9-clock GPIO + `SWRST` bus recovery, and periodic re-init on power-up delay.
- **Serial Telemetry & CLI:** Interrupt-driven `USART1` (`115200 8N1`, `RXNEIE`) accepting interactive commands without blocking the 20 Hz control loop.

## Repository Structure

```text
.
├── Startup/
│   └── startup_stm32f103c8.c   # Reset_Handler, .data/.bss init, 59-entry vector table
├── stm32f103c8.ld              # Linker script (64 KB Flash, 20 KB SRAM)
├── mcu/                        # Pure MCU peripheral register drivers (board-independent)
│   ├── Inc/                    # stm32f103xx.h, rcc.h, gpio.h, exti.h, nvic.h, tim.h, spi.h, i2c.h, adc.h, uart.h
│   └── Src/                    # Register-level implementations
├── bsp/                        # Board pinout & external device drivers
│   ├── Inc/                    # bme280.h, l298n.h, lcd1602.h, pot.h, button.h, led.h
│   └── Src/
└── application/
    ├── Inc/system.h            # Mode enums and system state interface
    └── Src/
        ├── main.c              # Entry point (System_Init + System_Task loop)
        └── system.c            # 20 Hz control loop, thermal override, LCD formatting, UART CLI
```

## Pinout (STM32F103C8T6)

| Pin | Peripheral / Mode | External Connection | Notes |
| :--- | :--- | :--- | :--- |
| `PA0` | `ADC1_IN0` (Analog Input) | 3590S Multi-Turn Pot (Wiper) | 0–3.3 V |
| `PA4` | GPIO Output Push-Pull | BME280 `CSB` | Active LOW, manual CS |
| `PA5` | `SPI1_SCK` (AF Push-Pull) | BME280 `SCL` | 1.125 MHz, Mode 0 |
| `PA6` | `SPI1_MISO` (Input Floating) | BME280 `SDO` | 3.3 V logic |
| `PA7` | `SPI1_MOSI` (AF Push-Pull) | BME280 `SDA` | 3.3 V logic |
| `PA8` | `TIM1_CH1` (AF Push-Pull) | L298N `IN3` (PWM) | 100 Hz PWM (`ENB` jumper ON) |
| `PA9` | `USART1_TX` (AF Push-Pull) | USB-to-TTL `RXD` | 115200 8N1 (5V-tolerant) |
| `PA10` | `USART1_RX` (Input Floating) | USB-to-TTL `TXD` | `RXNEIE` interrupt (5V-tolerant) |
| `PA13/PA14` | `SWDIO` / `SWCLK` | ST-Link V2 | Programming & OpenOCD debug |
| `PB1` | `EXTI1` (Input Pull-Up) | Tactile Push-Button to `GND` | Falling edge + 50 ms EMI filter |
| `PB6` | `I2C1_SCL` (AF Open-Drain) | LCD1602 (PCF8574) `SCL` | 100 kHz, 5V-tolerant (`FT`) |
| `PB7` | `I2C1_SDA` (AF Open-Drain) | LCD1602 (PCF8574) `SDA` | 100 kHz, 5V-tolerant (`FT`) |
| `PB11` | GPIO Output Push-Pull | L298N `IN4` | Fixed `LOW` (forward direction) |
| `PB13` | GPIO Output Push-Pull | Green Status LED (+ 330 Ω) | ON when BME280 + LCD healthy |
| `PC13` | GPIO Output Push-Pull | Onboard Blue Pill LED | 1 Hz heartbeat (active LOW) |

## UART CLI Commands (`115200 8N1`)

Commands are case-insensitive and terminated with `\r` or `\n`:

| Command | Action | Example Response |
| :--- | :--- | :--- |
| `STATUS` | Print live system telemetry | `MODE=LOW T=24.6C LMT=27.0C POT=2.46V PWM=42% COMM=OK` |
| `SET <20-40>` | Set thermal override threshold (°C) | `OK: Temp Limit = 30.0 C` |
| `MODE STANDBY` | Stop fan (`0%` PWM) | `OK: Mode = STANDBY` |
| `MODE LOW` | Select low speed range (`15%–50%`) | `OK: Mode = LOW` |
| `MODE HIGH` | Select high speed range (`55%–100%`) | `OK: Mode = HIGH` |
| `RESET` | Restore defaults (`STANDBY`, `27.0 °C`) | `OK: Defaults restored` |

## Build & Flash

- **Toolchain:** `arm-none-eabi-gcc` (STM32CubeIDE / GNU Make), OpenOCD, ST-Link V2.
- **Footprint (Debug `-O0`):** `10,784 B` Flash (`.text`), `12 B` `.data`, `1,660 B` `.bss`.
- **Flashing:**
  - Build in STM32CubeIDE (or `make -j all` inside `Debug/`).
  - Run `flash.bat` to program, verify, and reset via OpenOCD (`openocd_bluepill.cfg`), or run `start_openocd.bat` for GDB debugging on `localhost:3333`.
