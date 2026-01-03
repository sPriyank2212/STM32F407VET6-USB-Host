# Quick Start Guide

## STM32F407VET6 USB Host Dual Core - Quick Start

### Prerequisites

1. **STM32CubeIDE** (version 1.x or later)
2. **ST-LINK** debugger/programmer
3. **STM32F407VET6** development board
4. **USB cable** for ST-LINK connection
5. **USB devices** for testing (USB flash drive and/or HID device)

### Step 1: Import Project

1. Launch **STM32CubeIDE**
2. Select or create a workspace
3. Go to: **File → Import...**
4. Navigate to: **General → Existing Projects into Workspace**
5. Click **Next**
6. Click **Browse** and select this directory:
   ```
   /home/productionlab2/Documents/working_usb_jkrm/STM32-USB-Host-Library/STM32F407VET6_USB_Host_DualCore
   ```
7. Ensure **"STM32F407VET6_USB_Host_DualCore"** is checked
8. Click **Finish**

### Step 2: Verify Project Configuration

After import, verify the following:

#### Build Configuration:
- Right-click project → **Properties**
- Navigate to: **C/C++ Build → Settings**
- Verify:
  - **MCU**: STM32F407VETx
  - **Floating-point unit**: FPv4-SP-D16
  - **Floating-point ABI**: Hard

#### Preprocessor Symbols (Debug):
```
DEBUG
STM32F407xx
STM32F40_41xxx
USE_STDPERIPH_DRIVER
USE_USB_OTG_FS
USE_USB_OTG_HS
USE_EMBEDDED_PHY
USE_HOST_MODE
HSE_VALUE=8000000
```

#### Include Paths:
All should be correctly configured automatically:
- Core/Inc
- Drivers/STM32F4xx_StdPeriph_Driver/inc
- Drivers/CMSIS/Device/ST/STM32F4xx/Include
- Drivers/CMSIS/Include
- Drivers/STM32_USB_OTG_Driver/inc
- Middlewares/ST/STM32_USB_HOST_Library/Core/inc
- Middlewares/ST/STM32_USB_HOST_Library/Class/MSC/inc
- Middlewares/ST/STM32_USB_HOST_Library/Class/HID/inc
- Middlewares/Third_Party/fat_fs/inc
- USB_HOST/App
- USB_HOST/Target

### Step 3: Build Project

#### Option A: Using Menu
1. Right-click on project in **Project Explorer**
2. Select **Build Project**
3. Wait for build to complete

#### Option B: Using Keyboard
1. Select the project
2. Press **Ctrl + B**

#### Build Output:
- Check **Console** window for build messages
- Successful build will show:
  ```
  Finished building target: STM32F407VET6_USB_Host_DualCore.elf
  arm-none-eabi-size STM32F407VET6_USB_Host_DualCore.elf
     text    data     bss     dec     hex filename
    xxxxx    xxxx    xxxx   xxxxx    xxxx STM32F407VET6_USB_Host_DualCore.elf
  Finished building: default.size.stdout
  ```

### Step 4: Hardware Setup

1. **Connect ST-LINK**:
   - Connect ST-LINK to your PC via USB
   - Connect ST-LINK to STM32F407VET6 board (SWDIO, SWCLK, GND, VCC)

2. **Power the Board**:
   - Ensure the STM32F407VET6 board is powered (via ST-LINK or external 5V)

3. **USB Connections**:
   - **USB OTG HS** (PB12-PB15): Connect USB flash drive (via USB OTG cable/adapter)
   - **USB OTG FS** (PA9-PA12): Connect HID device (mouse/keyboard)

4. **Optional - Debug UART**:
   - Connect USB-to-Serial adapter to UART pins for debug messages
   - Check code for UART pin configuration

### Step 5: Flash and Debug

#### Flash the Device:
1. Right-click on project
2. Select **Debug As → STM32 Cortex-M C/C++ Application**
3. Click **OK** in the configuration dialog
4. The program will be flashed automatically

#### Debug Session:
- The debugger will stop at `main()` function
- Use debug controls:
  - **F8**: Resume
  - **F6**: Step Over
  - **F5**: Step Into
  - **F7**: Step Return
  - **Ctrl+F2**: Terminate debug session

### Step 6: Run and Test

#### Test USB FS (HID):
1. Connect a USB mouse or keyboard to USB FS port (PA9-PA12)
2. Monitor debug output for device detection
3. Expected output:
   ```
   USB FS: Device Connected
   USB FS: Enumerating...
   USB FS: HID Device Detected
   USB FS: Mouse/Keyboard Ready
   ```

#### Test USB HS (MSC):
1. Connect a USB flash drive to USB HS port (PB12-PB15)
2. Monitor debug output for device detection
3. Expected output:
   ```
   USB HS: Device Connected
   USB HS: Enumerating...
   USB HS: MSC Device Detected
   USB HS: Reading Capacity...
   USB HS: File System Mounted
   ```

### Step 7: Production Build (Release)

For production firmware:

1. Change build configuration:
   - Right-click project → **Build Configurations → Set Active → Release**
2. Build the project (Ctrl+B)
3. The optimized firmware will be in `Release/` directory
4. Flash using:
   - **ST-LINK Utility**
   - **STM32CubeProgrammer**
   - Or debug as usual

### Troubleshooting

#### Build Errors:

**Problem**: "undefined reference to..."
- **Solution**: Check that all source files are included in the build
- Verify: Project → Properties → C/C++ Build → Settings → Tool Settings

**Problem**: "cannot find -l..."
- **Solution**: Check linker settings include required libraries: `-lc -lm -lnosys`

**Problem**: Include file not found
- **Solution**: Verify all include paths are correctly set in compiler settings

#### Flash Errors:

**Problem**: "No ST-LINK detected"
- **Solution**:
  - Check ST-LINK USB connection
  - Install/update ST-LINK drivers
  - Try different USB port

**Problem**: "Cannot connect to target"
- **Solution**:
  - Check SWDIO/SWCLK connections
  - Verify target is powered
  - Try "Connect Under Reset" in debug configuration

#### Runtime Issues:

**Problem**: USB device not detected
- **Solution**:
  - Verify USB hardware connections
  - Check VBUS power supply
  - Ensure USB D+/D- pins are correctly connected
  - Verify USB clock is 48MHz

**Problem**: HardFault or crash
- **Solution**:
  - Check stack size is sufficient (increase in linker script if needed)
  - Verify heap size for dynamic allocations
  - Use debugger to find crash location

**Problem**: USB enumeration fails
- **Solution**:
  - Check USB configuration macros (USE_USB_OTG_FS, USE_USB_OTG_HS, USE_EMBEDDED_PHY)
  - Verify FIFO sizes in usb_conf.h
  - Ensure correct USB class drivers are included

### Memory Usage

Expected approximate memory usage:

#### Debug Build:
- **Flash**: ~80-120 KB (depends on features used)
- **RAM**: ~20-30 KB (depends on buffers and stack)

#### Release Build:
- **Flash**: ~60-90 KB (optimized for size)
- **RAM**: ~20-30 KB

To view exact memory usage, check the console output after building.

### Next Steps

1. **Customize Application**:
   - Modify `main.c` for your specific requirements
   - Update USB callback functions in `USB_HOST/App/`
   - Add your application logic

2. **Add Features**:
   - File operations on USB flash drive
   - Mouse/keyboard event handling
   - LED indicators
   - LCD display support

3. **Optimize**:
   - Adjust FIFO sizes if needed
   - Tune stack and heap sizes
   - Enable/disable specific peripheral drivers

### Support and Documentation

- **Project Info**: See `PROJECT_INFO.md` for detailed configuration
- **STM32F4 Reference Manual**: RM0090
- **STM32F407 Datasheet**: DS8626
- **USB Host Library Documentation**: See `Middlewares/ST/STM32_USB_HOST_Library/`

### Contact

For issues specific to this project, check the code comments and documentation in the source files.

---

**Last Updated**: 2026-01-03
**Project Version**: 1.0
**Compatible with**: STM32CubeIDE 1.x and later
