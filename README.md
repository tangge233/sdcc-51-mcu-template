# sdcc-mcs51-template

> STC89C52 (MCS-51) firmware development template with **xmake + SDCC** toolchain. Learning and developing MCS-51 just in VSCode.

[![xmake](https://img.shields.io/badge/build-xmake-0099FF)](https://xmake.io)
[![SDCC](https://img.shields.io/badge/compiler-SDCC-FF6600)](http://sdcc.sourceforge.net/)
[![Language](https://img.shields.io/badge/language-C23-blue)](https://en.wikipedia.org/wiki/C23_(C_standard_revision))
[![Target](https://img.shields.io/badge/target-MCS--51-8A2BE2)](https://en.cppreference.com/c/23)
[![License](https://img.shields.io/badge/license-MIT-green)](LICENSE)

---

## Overview

Bare-metal firmware template for 8051-family MCUs (STC89C52).  
Stripped `main.c` — wire up components and build.

- **Build**: [xmake](https://xmake.io) — modern, fast, cross-platform
- **Compiler**: [SDCC](http://sdcc.sourceforge.net/) (Small Device C Compiler)
- **Arch**: `mcs51`, output `.hex` / `.ihx` / `.bin`
- **Extra**: [Protothreads](https://dunkels.com/adam/pt/) included — cooperative threading in 2 bytes RAM

---

## Quick Start

Use command below to manage your project building artificts.

```bash
# Build firmware.hex
xmake

# Clean artifacts
xmake clean

# Remove all build output
xmake f -c
```

You should remove unused components manually due to SDCC has no ability to remove unused code.Otherwise, your hex file will be too large to be flashed to the MCU.

The timing is suitable for small module, optimization for code size and prechin demo board(12T).

---

## Project Layout

```
.
├── xmake.lua                 # Build config (SDCC, arch mcs51, --std-c23, --opt-code-size)
├── .gitignore                # Ignores .xmake/ build/
├── src/
│   ├── main.c                # Entry point — start coding here
│   ├── utils/                # Cross-component utilities
│   │   ├── delay.c           #  delay_10us(), delay_ms()
│   │   ├── convert.c         #  BCD/Decimal conversion
│   │   └── ring_buf.c        #  Lock-free ring buffer
│   └── components/           # Hardware peripheral drivers
│       ├── 74hc595.c         #    Shift register
│       ├── at24c02.c         #  EEPROM (I2C)
│       ├── button_status.c   #   Button state machine (IDLE→PRESSING→PRESSED→HOLD)
│       ├── ds1302.c          #  RTC clock
│       ├── ds18b20.c         #  °C temperature sensor (OneWire)
│       ├── i2c.c             #     I2C bus master
│       ├── ir.c              #   IR remote (NEC protocol, INT0)
│       ├── lcd1602.c         #  LCD 16×2 character display
│       ├── onewire.c         #  OneWire bus master
│       ├── uart.c            #  UART serial (with ring buffer option)
│       └── xpt2046.c         #  Touch controller (SPI-like)
├── include/
│   ├── main.h                # Includes <mcs51/stc89.h>
│   ├── utils/                # Headers matching src/utils/
│   └── components/           # Headers matching src/components/
├── lib/
│   └── pt/                   # Protothreads — lightweight cooperative threading
│       ├── pt.h
│       ├── pt-sem.h
│       └── ...
└── build/                    # Build output (gitignored)
```

---

## Component Drivers

| Component | Type | Interface | Features |
|-----------|------|-----------|----------|
| **74HC595** | Serial-in/parallel-out shift register | 3-wire SPI-like | `push()`, `latch()` |
| **AT24C02** | 256-byte EEPROM | I2C | Byte/page read/write, ready check |
| **Button Status** | Switch debounce state machine | GPIO | `IDLE → PRESSING → PRESSED → HOLD` |
| **DS1302** | Real-time clock | 3-wire | Read/write registers, burst mode |
| **DS18B20** | Temperature sensor (±0.5°C) | OneWire | 9~12 bit config, raw 16-bit read |
| **I2C** | Master bus | SCL/SDA (P2.1/P2.0) | Start/stop, byte/buffer, multi-transaction |
| **IR** | NEC protocol receiver | INT0 external interrupt | Address + command decode |
| **LCD1602** | Character LCD 16×2 | 4-bit parallel | Put char/str/int, cursor control |
| **OneWire** | Master bus | DQ (P3.7) | Reset, bit/byte read/write |
| **UART** | Serial communication | TXD/RXD | 4800~38400 baud, ring buffer mode, ISR hook |
| **XPT2046** | Touch-screen controller | SPI-like | 12-bit X/Y read |

---

## Utilities

- **`delay.h`** — `delay_10us(u16)`, `delay_ms(u16)` (busy-loop)
- **`convert.h`** — `convert_bcd2dec()`, `convert_dec2bcd()`
- **`ring_buf.h`** — `RingBuf` struct, push/pop/is_empty/is_full/count
- **`types.h`** — Portable typedefs: `u8/u16/u32`, `i8/i16/i32`, `f16/f32`

---

## Pin Mapping

Defaults (`#define` before include to override):

This pin map is designed for prechin 51 demo board. Change the pin define if you are using different demo board.

| Component | Pin | Alt |
|-----------|-----|-----|
| LCD1602 RS | P2.6 | |
| LCD1602 RW | P2.5 | |
| LCD1602 EN | P2.7 | |
| LCD1602 Data | P0 | |
| I2C SCL | P2.1 | |
| I2C SDA | P2.0 | |
| OneWire DQ | P3.7 | |
| UART TX/RX | P3.0/P3.1 | |
| DS1302 CE/SCLK/IO | P3.5/P3.6/P3.4 | |
| 74HC595 DS/SH/ST | P3.4/P3.6/P3.5 | |
| XPT2046 DIN/DOUT/CS/CLK | P3.4/P3.7/P3.5/P3.6 | |
| IR Receiver | INT0 (P3.2) | |

---

## Build Configuration

`xmake.lua` highlights:

```lua
set_toolchains("sdcc")          -- SDCC compiler
set_arch("mcs51")               -- 8051 target
add_cflags("--std-c23")         -- C23 standard
add_cflags("--opt-code-size")   -- Optimize for size
after_build(function ()         -- Auto-convert .ihx → .hex
    packihx ...
end)
```

Toggle `--opt-code-speed`, memory model (`--model-large`), or linker layout with configurable `--code-loc`, `--xram-loc`, `--stack-loc`.

---

## Protothreads

The template includes [Protothreads](https://dunkels.com/adam/pt/) — stackless cooperative threads using just **2 bytes** of RAM per thread.

```c
#include "lib/pt/pt.h"

PT_THREAD(task(struct pt *pt))
{
    PT_BEGIN(pt);
    while (1) {
        /* cooperative yield */
        PT_YIELD(pt);
    }
    PT_END(pt);
}
```

Ideal for sensor polling, UI loops, and protocol state machines without full RTOS.

---

## VS Code Support

`.vscode/` contains pre-configured `c_cpp_properties.json` and `compile_commands.json` for IntelliSense.

---

## License

MIT
