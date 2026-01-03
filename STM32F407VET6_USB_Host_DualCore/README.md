# STM32F407VET6 USB Dual Host Project

## Overview

This project implements a **dual USB Host** solution for the **STM32F407VET6 Black Board**, supporting:

- **USB HS (with embedded PHY)**: **MSC Host** for USB Flash Drives/Pendrives
- **USB FS**: **HID Host** for USB Mouse/Keyboard

Both USB ports operate **simultaneously** and independently.

---

## Hardware Requirements

### 1. STM32F407VET6 Black Board
- MCU: STM32F407VET6 (ARM Cortex-M4, 168 MHz)
- Flash: 512 KB
- RAM: 128 KB
- Package: LQFP100

### 2. USB Hardware

#### USB HS Port (for Pendrive/Flash Drive)
**Pins:** PB12-PB15
| Pin   | Function | Description          |
|-------|----------|----------------------|
| PB12  | ID       | USB OTG ID line      |
| PB13  | VBUS     | VBUS sense           |
| PB14  | DM       | USB Data Minus       |
| PB15  | DP       | USB Data Plus        |

**VBUS Control:** PC4 (GPIO output to 5V power switch)

#### USB FS Port (for Mouse/Keyboard)
**Pins:** PA9-PA12
| Pin   | Function | Description          |
|-------|----------|----------------------|
| PA9   | VBUS     | VBUS sense           |
| PA10  | ID       | USB OTG ID line      |
| PA11  | DM       | USB Data Minus       |
| PA12  | DP       | USB Data Plus        |

**VBUS Control:** PC5 (GPIO output to 5V power switch)

### 3. External Circuitry Required

#### VBUS Power Switching Circuit
You **MUST** add external 5V power switches controlled by PC4 and PC5:

**Recommended IC:** TPS2051B, MIC2026, or similar USB power switch

**Example Circuit (per USB port):**
```
STM32 PC4/PC5 ──┐
                │
              ┌─┴─┐
              │TPS│ 5V Power Switch
              │2051│
              └─┬─┘
                │
                └── USB VBUS (Pin 1)
```

Alternatively, use P-Channel MOSFET:
```
         5V ──┐
              │
         ┌────┴────┐
         │ P-MOSFET│
         │(IRF9540)│
         └────┬────┘
              │
STM32 PC4 ────┤ Gate (via 10kΩ)
              │
              └── USB VBUS
```

#### USB Type-A Connectors
- **2x USB Type-A Female connectors**
- Standard USB pinout:
  1. VBUS (+5V)
  2. D-
  3. D+
  4. GND

### 4. Debug UART
**Pins:** PA9/PA10 (shared with USB FS - use different USART if needed, recommend USART2 on PA2/PA3)

| Pin   | Function | Baud Rate |
|-------|----------|-----------|
| PA9   | USART1_TX| 115200    |
| PA10  | USART1_RX| 8N1       |

**Note:** If PA9/PA10 conflict with USB FS, modify `uart_debug.h` to use USART2 (PA2/PA3) instead.

### 5. LED Indicator
- **PA6**: Status LED (heartbeat)

---

## Pin Configuration Summary

| Peripheral    | STM32 Pin  | Function        | Direction |
|---------------|------------|-----------------|-----------|
| USB HS        | PB12       | OTG_HS_ID       | I/O       |
|               | PB13       | OTG_HS_VBUS     | Input     |
|               | PB14       | OTG_HS_DM       | I/O       |
|               | PB15       | OTG_HS_DP       | I/O       |
| USB FS        | PA9        | OTG_FS_VBUS     | Input     |
|               | PA10       | OTG_FS_ID       | I/O       |
|               | PA11       | OTG_FS_DM       | I/O       |
|               | PA12       | OTG_FS_DP       | I/O       |
| VBUS Control  | PC4        | HS_VBUS_EN      | Output    |
|               | PC5        | FS_VBUS_EN      | Output    |
| Debug UART    | PA9        | USART1_TX       | Output    |
|               | PA10       | USART1_RX       | Input     |
| Status LED    | PA6        | GPIO_OUTPUT     | Output    |

---

## Software Features

### USB HS - Mass Storage Class (MSC) Host
- **Detect** USB Flash Drives automatically
- **Read/Write** files using FatFS filesystem
- **Support** FAT12/FAT16/FAT32 formats
- **Hot-plug** detection and removal handling

### USB FS - Human Interface Device (HID) Host
- **Mouse** support with position tracking
- **Keyboard** support (QWERTY/AZERTY layouts)
- **Real-time** input data parsing
- **Hot-plug** detection

### Debug Features
- **UART output** at 115200 baud for status messages
- **LED heartbeat** indicator
- **Device enumeration** information
- **Connection/disconnection** events logged

---

## Project Structure

```
STM32F407VET6_USB_Host_DualCore/
├── Core/
│   ├── Inc/
│   │   ├── main.h
│   │   ├── stm32f4xx_conf.h
│   │   ├── stm32f4xx_it.h
│   │   ├── usb_conf.h
│   │   └── uart_debug.h
│   └── Src/
│       ├── main.c
│       ├── stm32f4xx_it.c
│       ├── system_stm32f4xx.c
│       ├── startup_stm32f407xx.s
│       └── uart_debug.c
├── USB_HOST/
│   ├── App/
│   │   ├── usb_host.h
│   │   ├── usbh_msc_usr.c/h
│   │   └── usbh_hid_usr.c/h
│   └── Target/
│       └── usb_bsp.c
├── Drivers/
│   ├── CMSIS/
│   ├── STM32F4xx_StdPeriph_Driver/
│   └── STM32_USB_OTG_Driver/
├── Middlewares/
│   ├── ST/STM32_USB_HOST_Library/
│   └── Third_Party/fat_fs/
├── STM32F407VETX_FLASH.ld
├── .project
├── .cproject
└── README.md (this file)
```

---

## How to Build and Flash

### Using STM32CubeIDE

1. **Import Project:**
   - Open STM32CubeIDE
   - `File` → `Import` → `Existing Projects into Workspace`
   - Select `STM32F407VET6_USB_Host_DualCore` directory
   - Click `Finish`

2. **Build:**
   - Right-click on project → `Build Project`
   - Or press `Ctrl+B`

3. **Flash:**
   - Connect ST-LINK/V2 to your STM32F407VET6 board
   - Right-click on project → `Run As` → `STM32 C/C++ Application`

### Using Make (Alternative)

```bash
cd STM32F407VET6_USB_Host_DualCore
make clean
make -j4
make flash  # requires st-flash or openocd
```

---

## Usage Instructions

### 1. Power Up Sequence
1. Connect STM32F407VET6 to power
2. Connect ST-LINK debugger (optional, for programming)
3. Connect USB-to-Serial adapter to PA9/PA10 (115200 baud)
4. Open serial terminal (e.g., PuTTY, TeraTerm, minicom)

### 2. Testing USB HS (Pendrive)
1. Insert USB Flash Drive into **USB HS connector** (PB12-15)
2. Observe UART output for enumeration
3. LED will blink during file operations
4. Files can be read/written via FatFS

**Expected UART Output:**
```
USB HS: Device Connected
USB HS: MSC Device Detected
USB HS: Manufacturer: SanDisk
USB HS: Product: USB Flash Drive
USB HS: Enumeration Done
USB HS: MSC Ready
```

### 3. Testing USB FS (Mouse/Keyboard)
1. Insert USB Mouse or Keyboard into **USB FS connector** (PA9-12)
2. Observe UART output for HID data
3. Move mouse or press keys
4. Real-time data will be printed to UART

**Expected UART Output (Mouse):**
```
USB FS: Device Connected
USB FS: HID Device Detected
USB FS: Product: USB Optical Mouse
USB FS: Enumeration Done
USB FS: HID Ready
Mouse: X=10, Y=-5, Buttons=0x00
Mouse: X=15, Y=0, Buttons=0x01  (Left button pressed)
```

**Expected UART Output (Keyboard):**
```
USB FS: Device Connected
USB FS: HID Device Detected
USB FS: Product: USB Keyboard
USB FS: Enumeration Done
USB FS: HID Ready
Key Pressed: 'H'
Key Pressed: 'E'
Key Pressed: 'L'
Key Pressed: 'L'
Key Pressed: 'O'
```

### 4. Simultaneous Operation
- Both USB ports work **independently** and **simultaneously**
- You can have a pendrive on HS and a keyboard on FS at the same time
- Each port has its own state machine and doesn't interfere with the other

---

## Troubleshooting

### Device Not Detected

**Problem:** USB device not recognized
**Solutions:**
1. Check VBUS power switch circuit - must provide 5V to USB device
2. Verify GPIO pins are correctly connected
3. Check USB connector wiring (especially D+/D- polarity)
4. Try different USB device
5. Monitor UART output for enumeration errors

### Build Errors

**Problem:** Compilation fails
**Solutions:**
1. Ensure all library paths are included
2. Check compiler defines: `STM32F40_41xxx`, `USE_STDPERIPH_DRIVER`
3. Verify linker script is for STM32F407VET6 (512KB Flash)

### VBUS Power Issues

**Problem:** Device draws too much current
**Solutions:**
1. Use proper USB power switch IC rated for 500mA+
2. Add 10µF capacitor on VBUS line
3. Check 5V power supply can provide enough current
4. Use external powered USB hub if needed

### UART Conflict

**Problem:** PA9/PA10 used by both UART and USB FS
**Solutions:**
1. Modify `uart_debug.h` to use USART2 (PA2/PA3)
2. Or use USART3 (PB10/PB11)
3. Update GPIO configuration accordingly

---

## Technical Notes

### Why Embedded PHY on USB HS?

The STM32F407VET6 **does not have an external ULPI PHY** chip like the official EVAL boards. Therefore, we use the **embedded Full Speed PHY** on the HS core. This means:

- USB HS operates in **Full Speed mode** (12 Mbps), not High Speed (480 Mbps)
- No external PHY chip required
- Pins PB12-15 are used instead of ULPI interface pins
- Functionally identical for most applications (flash drives, keyboards, mice)

### Clock Configuration

The project uses:
- **System Clock:** 168 MHz (from PLL)
- **USB HS Clock:** 48 MHz (from PLLQ)
- **USB FS Clock:** 48 MHz (from PLLQ)
- **APB1:** 42 MHz
- **APB2:** 84 MHz

### Memory Usage

**Flash:** ~150-200 KB (depending on optimization)
**RAM:** ~20-30 KB
**Available:** 512 KB Flash, 128 KB RAM (plenty of headroom)

---

## Customization

### Change VBUS GPIO Pins

Edit `USB_HOST/Target/usb_bsp.c`:

```c
// For USB HS VBUS control
#define HOST_POWERSW_HS_PORT               GPIOC
#define HOST_POWERSW_HS_VBUS               GPIO_Pin_4  // Change this

// For USB FS VBUS control
#define HOST_POWERSW_FS_PORT               GPIOC
#define HOST_POWERSW_FS_VBUS               GPIO_Pin_5  // Change this
```

### Change Debug UART

Edit `Core/Inc/uart_debug.h`:

```c
#define DEBUG_USART                 USART2  // Change from USART1
#define DEBUG_USART_CLK             RCC_APB1Periph_USART2
#define DEBUG_USART_GPIO_PORT       GPIOA
#define DEBUG_USART_TX_PIN          GPIO_Pin_2   // Change pins
#define DEBUG_USART_RX_PIN          GPIO_Pin_3
```

### Add File Operations (MSC)

See `USB_HOST/App/usbh_msc_usr.c` for examples of:
- Reading files
- Writing files
- Listing directory contents
- Using FatFS API

---

## API Reference

### Main Functions

```c
/* Initialize USB Host */
void USB_Host_Init(void);

/* Process USB Host tasks (call in main loop) */
void USB_Host_Process(void);

/* UART debug output */
void UART_Printf(const char *format, ...);
```

### USB Host Callbacks

See `Middlewares/ST/STM32_USB_HOST_Library/Core/inc/usbh_core.h` for all available callbacks.

---

## License

This project is based on STMicroelectronics USB Host Library V2.1.0
Licensed under MCD-ST Liberty SW License Agreement V2

---

## Credits

- **Original Library:** STMicroelectronics
- **Adapted for:** STM32F407VET6 Black Board
- **Date:** January 2025

---

## Support

For issues or questions:
1. Check UART debug output for error messages
2. Verify hardware connections per this README
3. Review STM32F4 Reference Manual (RM0090) Chapter 35-36 (USB OTG)

---

## Version History

**v1.0 (2025-01-03)**
- Initial release
- Dual USB Host (HS + FS) support
- MSC and HID classes implemented
- UART debug output
- STM32CubeIDE project structure

---

**Happy Coding! 🚀**
