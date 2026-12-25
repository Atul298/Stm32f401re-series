# Stm32f401re-series
Here I upload the code for my embedded series on linkedin page - www.linkedin.com/in/atul-kumar-gupta-104621140 
# STM32F401RE SPI Test with MCP2515

Gets SPI communication working between an STM32F401RE and an MCP2515 CAN controller, validates it at register level and measures throughput. It tests the SPI link only, not CAN bus communication.

## Requirements
- STM32F401RE board
- MCP2515 CAN controller module
- Jumper wires and USB cable
- STM32CubeIDE

## Wiring
Check the pins against the `.ioc` file.

| MCP2515 | STM32F401RE |
|---|---|
| SCK | TODO |
| SI | TODO (MOSI) |
| SO | TODO (MISO) |
| CS | TODO |
| VCC | TODO |
| GND | GND |

## Build and run
1. In STM32CubeIDE: File > Import > Existing Projects into Workspace.
2. Select this folder, then build.
3. Connect the board and click Run or Debug.

## What is tested
- MCP2515 RESET, register READ and register WRITE
- Read-after-write check
- Timing with the DWT cycle counter

| Check | Result |
|---|---|
| CANSTAT after reset | 0x80 |
| CANCTRL after reset | 0x87 |
| CANCTRL after writing 0x85 | 0x85 |

## Throughput
| SPI clock | Transfer size | Measured | Share of raw bus rate |
|---|---|---|---|
| 2.625 MHz | 30,000 bytes | 136 kB/s | about 41% |
| 5.25 MHz | 30,000 bytes | 170 kB/s | about 26% |
| 5.25 MHz | 256 bytes | 287 kB/s | about 44% |
| 5.25 MHz | 8,192 bytes | about 291 kB/s | about 44% |

Doubling the clock did not double throughput. CS handling, HAL calls, transaction setup and other software overhead take a significant share of the time. Keeping CS asserted for bulk transfers reduced that overhead.

## Debugging notes
**Problem:** register reads returned 0x00 or 0xFF.

**Cause:** CS was not being driven low correctly.

**Fix:** tested the CS GPIO on its own (high read back as 1, low as 0), then SPI communication behaved correctly.

Approach: GPIO > SPI signals > protocol > registers > timing > throughput.

## Next
Measure message transfer over I2C.