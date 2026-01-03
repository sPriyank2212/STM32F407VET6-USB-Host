# STM32F407VET6 USB Host Dual Core Project

## Project Overview

This is a complete STM32CubeIDE project for the STM32F407VET6 microcontroller implementing a dual USB Host configuration:

- **USB OTG HS (with embedded PHY)**: MSC Host for USB Flash Drives
- **USB OTG FS**: HID Host for Mouse/Keyboard devices

## Hardware Specifications

- **MCU**: STM32F407VET6
- **Flash**: 512KB
- **RAM**: 128KB (SRAM) + 64KB (CCM-RAM)
- **Core**: ARM Cortex-M4F with FPU
- **FPU**: Hardware FPv4-SP (Single Precision)
- **External Crystal**: 8MHz HSE

## Project Structure

```
STM32F407VET6_USB_Host_DualCore/
├── .cproject                          # Eclipse CDT build configuration
├── .project                           # Eclipse project configuration
├── .settings/                         # IDE settings
│   ├── language.settings.xml         # Language settings for indexer
│   └── stm32cubeide.project.prefs    # STM32CubeIDE preferences
├── Core/
│   ├── Inc/                          # Core header files
│   │   ├── main.h
│   │   ├── stm32f4xx_conf.h         # StdPeriph library configuration
│   │   ├── stm32f4xx_it.h           # Interrupt handlers
│   │   ├── usb_conf.h               # USB OTG configuration
│   │   └── uart_debug.h
│   └── Src/                          # Core source files
│       ├── main.c                    # Main application
│       ├── startup_stm32f407xx.s    # Startup assembly
│       ├── stm32f4xx_it.c           # Interrupt handlers implementation
│       ├── system_stm32f4xx.c       # System initialization
│       └── uart_debug.c
├── Drivers/
│   ├── CMSIS/                        # ARM CMSIS
│   │   ├── Device/ST/STM32F4xx/     # STM32F4 device files
│   │   └── Include/                  # CMSIS core headers
│   ├── STM32F4xx_StdPeriph_Driver/  # Standard Peripheral Library
│   │   ├── inc/                      # StdPeriph headers
│   │   └── src/                      # StdPeriph sources
│   └── STM32_USB_OTG_Driver/        # USB OTG low-level driver
│       ├── inc/                      # USB OTG headers
│       └── src/                      # USB OTG sources
├── Middlewares/
│   ├── ST/STM32_USB_HOST_Library/   # USB Host middleware
│   │   ├── Core/                     # USB Host core
│   │   └── Class/                    # USB Host classes
│   │       ├── HID/                  # HID class (Mouse/Keyboard)
│   │       └── MSC/                  # MSC class (Flash Drive)
│   └── Third_Party/fat_fs/          # FAT File System
│       ├── inc/
│       └── src/
├── USB_HOST/
│   ├── App/                          # USB Host application
│   │   ├── usbh_hid_usr.c/.h        # HID user callbacks
│   │   └── usbh_msc_usr.c/.h        # MSC user callbacks
│   └── Target/                       # USB Host target config
│       ├── usbh_conf.h              # USB Host configuration
│       └── usb_bsp.c                # Board support package
└── STM32F407VETX_FLASH.ld           # Linker script
```

## Compiler Definitions (Macros)

The following preprocessor macros are defined for the project:

### Debug Build:
- `DEBUG` - Enable debug mode
- `STM32F407xx` - STM32F407 device family
- `STM32F40_41xxx` - Legacy compatibility macro
- `USE_STDPERIPH_DRIVER` - Use Standard Peripheral Library
- `USE_USB_OTG_FS` - Enable USB OTG Full Speed
- `USE_USB_OTG_HS` - Enable USB OTG High Speed
- `USE_EMBEDDED_PHY` - Use embedded PHY (STM32F407VET6 has no external ULPI)
- `USE_HOST_MODE` - Enable USB Host mode
- `HSE_VALUE=8000000` - External crystal frequency (8MHz)

### Release Build:
Same as Debug, but without `DEBUG` macro.

## Include Paths

All necessary include paths are configured:

1. `Core/Inc` - Application headers
2. `Drivers/STM32F4xx_StdPeriph_Driver/inc` - StdPeriph headers
3. `Drivers/CMSIS/Device/ST/STM32F4xx/Include` - STM32F4 device headers
4. `Drivers/CMSIS/Include` - CMSIS core headers
5. `Drivers/STM32_USB_OTG_Driver/inc` - USB OTG driver headers
6. `Middlewares/ST/STM32_USB_HOST_Library/Core/inc` - USB Host core headers
7. `Middlewares/ST/STM32_USB_HOST_Library/Class/MSC/inc` - MSC class headers
8. `Middlewares/ST/STM32_USB_HOST_Library/Class/HID/inc` - HID class headers
9. `Middlewares/Third_Party/fat_fs/inc` - FatFS headers
10. `USB_HOST/App` - USB application headers
11. `USB_HOST/Target` - USB target configuration headers

## Compiler Settings

### Debug Configuration:
- **Optimization**: `-Og` (Debug optimized)
- **Debug Level**: `-g3` (Maximum debug information)
- **FPU**: `-mfpu=fpv4-sp-d16` (Single precision FPU)
- **Float ABI**: `-mfloat-abi=hard` (Hardware floating point)
- **Warnings**: Standard GCC warnings
- **Function Sections**: `-ffunction-sections` (Enabled for dead code elimination)
- **Data Sections**: `-fdata-sections` (Enabled for dead code elimination)
- **Stack Usage**: `-fstack-usage` (Generate stack usage information)

### Release Configuration:
- **Optimization**: `-Os` (Optimize for size)
- **Debug Level**: None
- Other settings same as Debug

## Linker Settings

- **Linker Script**: `STM32F407VETX_FLASH.ld`
- **Libraries**: `-lc -lm -lnosys`
- **Garbage Collection**: `-Wl,--gc-sections` (Remove unused sections)
- **Map File**: Generated as `${BuildArtifactFileBaseName}.map`
- **Memory Usage**: `--print-memory-usage` (Print memory usage after linking)

## Memory Configuration

### Flash Memory (FLASH):
- **Start Address**: 0x08000000
- **Size**: 512KB (0x80000)
- **Usage**: Program code and constants

### RAM (SRAM):
- **Start Address**: 0x20000000
- **Size**: 128KB (0x20000)
- **Usage**: Variables, stack, heap

### CCM-RAM (Core Coupled Memory):
- **Start Address**: 0x10000000
- **Size**: 64KB (0x10000)
- **Usage**: Fast access memory (optional, for time-critical data)

### Stack and Heap:
- **Stack End**: 0x20020000 (end of SRAM)
- **Minimum Heap**: 512 bytes (0x200)
- **Minimum Stack**: 1024 bytes (0x400)

## USB Configuration

### USB OTG FS (Full Speed):
- **Speed**: 12 Mbps
- **Pins**: PA9-PA12
- **Class**: HID Host (Mouse/Keyboard)
- **RX FIFO**: 128 words
- **TX Non-Periodic FIFO**: 96 words
- **TX Periodic FIFO**: 96 words

### USB OTG HS (High Speed - Embedded PHY):
- **Speed**: 12 Mbps (Full Speed mode on HS core)
- **Pins**: PB12-PB15
- **Class**: MSC Host (USB Flash Drive)
- **RX FIFO**: 512 words
- **TX Non-Periodic FIFO**: 256 words
- **TX Periodic FIFO**: 256 words
- **PHY**: Embedded (USE_EMBEDDED_PHY)

## Build Configurations

The project includes two build configurations:

1. **Debug**: Optimized for debugging with full debug symbols
2. **Release**: Optimized for size with minimal debug information

## Source Files Exclusions

The following files/directories are excluded from build:

- `Drivers/CMSIS/Device/ST/STM32F2xx` - Not used for STM32F4
- `Drivers/CMSIS/Device/ST/STM32F10x` - Not used for STM32F4
- `Drivers/STM32_USB_OTG_Driver/src/usb_bsp_template.c` - Template file (implementation in USB_HOST/Target/usb_bsp.c)
- `Middlewares/ST/STM32_USB_Host_Library` - Typo directory (uses correct STM32_USB_HOST_Library)

## Importing into STM32CubeIDE

1. Open STM32CubeIDE
2. File → Import → General → Existing Projects into Workspace
3. Browse to the project directory
4. Select "STM32F407VET6_USB_Host_DualCore"
5. Click "Finish"

The project should be ready to build immediately.

## Building the Project

1. Right-click on the project in Project Explorer
2. Select "Build Project" or press Ctrl+B
3. The build output will be in the `Debug/` or `Release/` directory

## Debugging

1. Connect ST-LINK to your STM32F407VET6 board
2. Right-click on the project
3. Select "Debug As → STM32 Cortex-M C/C++ Application"
4. The debug configuration is pre-configured in `STM32F407VET6_USB_Host_DualCore Debug.launch`

## USB Host Dual Core Architecture

This project implements a dual USB Host configuration:

### USB HS Core (MSC):
- Initializes USB_OTG_HS peripheral with embedded PHY
- Detects USB flash drive connection
- Enumerates MSC device
- Mounts FAT file system
- Allows file operations (read/write)

### USB FS Core (HID):
- Initializes USB_OTG_FS peripheral
- Detects HID device connection (Mouse or Keyboard)
- Enumerates HID device
- Processes HID reports
- Provides mouse position and keyboard key data

Both USB cores operate simultaneously and independently.

## Important Notes

1. **PHY Configuration**: STM32F407VET6 does NOT have external ULPI PHY, so `USE_EMBEDDED_PHY` must be defined
2. **HS Speed Limitation**: With embedded PHY, USB HS operates at Full Speed (12 Mbps)
3. **Pin Configuration**: Ensure USB pins are properly configured in your hardware
4. **VBUS Detection**: External VBUS detection circuit may be required depending on your board
5. **Pull-up Resistors**: USB DP/DM lines require proper pull-up/pull-down resistors

## Troubleshooting

### Build Errors:
- Verify all include paths are correct
- Check that all required source files are included
- Ensure macros are defined correctly

### USB Not Detecting:
- Check USB pin configuration
- Verify VBUS is present
- Ensure correct PHY configuration (USE_EMBEDDED_PHY)
- Check USB clock configuration (must be 48MHz)

### Linker Errors:
- Verify linker script path is correct
- Check memory sizes match your device
- Ensure all libraries are linked

## License

This project uses ST Microelectronics libraries and middleware, which are subject to their respective licenses. Please refer to individual library documentation for license terms.

## Project Created

This STM32CubeIDE project structure was created on: 2026-01-03
Compatible with STM32CubeIDE version 1.x and later.
