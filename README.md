# FRDM-MCXA153 Bare-Metal Programming

A hands-on bare-metal programming project for the **NXP FRDM-MCXA153 development board**, starting with direct register-level GPIO control and gradually building towards reusable peripheral drivers.

The goal of this project is to understand how the microcontroller works internally by studying the reference manual, analyzing generated assembly, and configuring hardware registers directly without relying on SDK GPIO APIs or HAL functions.

## 🎯 Project Goals

- Understand the MCXA153 clock and reset architecture.
- Learn memory-mapped peripheral registers.
- Configure GPIO pins using direct register access.
- Write reusable peripheral drivers from scratch.
- Understand startup code, linker scripts, and the ARM Cortex-M33 toolchain.
- Analyze compiler-generated assembly.
- Build and flash firmware entirely from the terminal.

## 🛠️ Hardware and Software

| Component | Details |
|---|---|
| Development board | NXP FRDM-MCXA153 |
| Microcontroller | MCXA153 |
| CPU Core | ARM Cortex-M33 |
| Architecture | ARMv8-M |
| CPU Clock | 48 MHz |
| Operating System | Arch Linux |
| Compiler | ARM GNU Toolchain 14.2 |
| SDK | MCUXpresso SDK 26.09.00 |
| Flashing Tool | NXP LinkServer |
| Build System | GNU Make |

## 📁 Project Structure

```text
NXP_FRDM_MCAX153_Register_Lavel/
│
├── drivers/
│   └── delay.c
│
├── header/
│   ├── frdm153.h
│   └── delay.h
│
├── src/
│   └── main.c
│
├── startup/
├── linker/
├── tests/
├── docs/
│   └── delay_calculation.md
│
├── Makefile
├── README.md
│
└── build/
    ├── firmware.elf
    ├── firmware.bin
    └── firmware.map
```

The `build/` directory is generated automatically and should generally not be committed to Git.

## 🚀 Current Progress

### 1. GPIO LED Blinking — Completed

Successfully configured the blue LED using direct register manipulation.

The implementation covers:

1. Enabling the PORT3 and GPIO3 peripheral clocks.
2. Releasing PORT3 and GPIO3 from reset.
3. Configuring the GPIO pin as an output.
4. Configuring the pin multiplexing.
5. Toggling the output using the GPIO toggle register.

**Registers used:**

| Register | Purpose |
|---|---|
| `MRCC0_CC1_SET` | Enable peripheral clocks |
| `MRCC0_RC1_SET` | Release peripheral reset |
| `RGPIO3_PDDR` | Configure GPIO direction |
| `PORT3_PC0` | Configure pin multiplexing |
| `RGPIO3_PTOR` | Toggle GPIO output |

The LED was successfully tested on the physical FRDM-MCXA153 board.

### 2. Custom Software Delay Driver — Completed

Created a reusable delay driver instead of keeping delay logic inside `main.c`.

**Files:**

- `drivers/delay.c`
- `header/delay.h`

The driver provides:

- `delay_us()` — Microsecond-based software delay.
- `delay_ms()` — Millisecond-based software delay.

The implementation uses an ARM assembly loop and a calibrated loop count based on the configured 48 MHz CPU clock.

For the detailed explanation of the delay calculation, assembly instructions, cycle analysis, and references, see:

**[`docs/delay_calculation.md`](docs/delay_calculation.md)**

## ⚙️ Build System

This project uses a custom Makefile to compile and link the firmware.

### Build firmware

```bash
make
```

Generates:

- `firmware.elf` — ELF executable.
- `firmware.bin` — Raw binary for flashing.
- `firmware.map` — Linker memory map.

### Clean build files

```bash
make clean
```

Removes generated build files without deleting source files.

### Flash the board

```bash
make flash
```

Builds the firmware if necessary, erases the existing flash, and programs the binary onto the board using LinkServer.

## 📚 Learning Resources

The primary reference for this project is the official NXP MCX A-Series Reference Manual:

**MCX A153, A152, A143, A142, A133, A132 Reference Manual**

Document ID: `MCXAP64M96FS3RM`

Additional resources:

- [NXP MCUXpresso SDK](https://github.com/nxp-mcuxpresso/mcux-sdk)
- [ARM Cortex-M33 Technical Reference Manual](https://developer.arm.com/documentation/100235/latest/)
- [ARMv8-M Architecture Reference Manual](https://developer.arm.com/documentation/ddi0553/latest/)
- [ARM GNU Toolchain](https://developer.arm.com/Tools%20and%20Software/GNU%20Toolchain)

The MCUXpresso SDK is used for supporting infrastructure such as startup code, system initialization, device headers, and the linker script. GPIO configuration and control are implemented using direct register access rather than SDK GPIO functions.

## 🧠 Development Philosophy

This project follows a simple approach:

1. Read the relevant section of the reference manual.
2. Understand the peripheral's clock and reset requirements.
3. Identify the required registers and bit fields.
4. Implement register definitions.
5. Write and test the peripheral functionality.
6. Inspect the generated assembly when necessary.
7. Turn working implementations into reusable drivers.

The intention is not just to make the hardware work, but to understand **why it works**.

## 🗺️ Roadmap

- [x] Bare-metal GPIO LED blinking
- [x] Custom register definitions
- [x] Custom Makefile
- [x] Terminal-based firmware flashing
- [x] Reusable software delay driver
- [x] Microsecond and millisecond delay functions
- [x] Assembly-level delay loop analysis
- [ ] Hardware-verified delay calibration
- [ ] Reusable GPIO driver
- [ ] Input GPIO and push-button handling
- [ ] Clock configuration driver
- [ ] SysTick-based delay
- [ ] UART driver
- [ ] Interrupt handling
- [ ] Timer and PWM drivers
- [ ] I2C driver
- [ ] SPI driver

## 🤝 Contributions

Suggestions, improvements, and contributions are welcome!

If you're also learning bare-metal programming on the MCXA153, feel free to explore the code, experiment with the registers, and contribute your implementations.

**Learn the hardware. Understand the registers. Build from scratch.**
