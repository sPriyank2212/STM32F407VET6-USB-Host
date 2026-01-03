#!/bin/bash
#
# Project Structure Verification Script
# STM32F407VET6 USB Host Dual Core
#
# This script verifies that all required project files exist
#

echo "=========================================="
echo "STM32CubeIDE Project Verification"
echo "STM32F407VET6 USB Host Dual Core"
echo "=========================================="
echo ""

PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$PROJECT_DIR"

ERRORS=0
WARNINGS=0

# Function to check if file exists
check_file() {
    if [ -f "$1" ]; then
        echo "✓ Found: $1"
        return 0
    else
        echo "✗ MISSING: $1"
        ((ERRORS++))
        return 1
    fi
}

# Function to check if directory exists
check_dir() {
    if [ -d "$1" ]; then
        echo "✓ Found: $1/"
        return 0
    else
        echo "✗ MISSING: $1/"
        ((ERRORS++))
        return 1
    fi
}

# Function to check optional file
check_optional() {
    if [ -f "$1" ]; then
        echo "✓ Found: $1 (optional)"
        return 0
    else
        echo "⚠ Optional: $1 (not found)"
        ((WARNINGS++))
        return 1
    fi
}

echo "Checking STM32CubeIDE Project Files..."
echo "--------------------------------------"
check_file ".project"
check_file ".cproject"
check_file "STM32F407VETX_FLASH.ld"
check_file "STM32F407VET6_USB_Host_DualCore Debug.launch"
check_dir ".settings"
check_file ".settings/language.settings.xml"
check_file ".settings/stm32cubeide.project.prefs"
echo ""

echo "Checking Core Files..."
echo "--------------------------------------"
check_dir "Core/Inc"
check_dir "Core/Src"
check_file "Core/Inc/main.h"
check_file "Core/Inc/stm32f4xx_conf.h"
check_file "Core/Inc/stm32f4xx_it.h"
check_file "Core/Inc/usb_conf.h"
check_file "Core/Src/main.c"
check_file "Core/Src/stm32f4xx_it.c"
check_file "Core/Src/system_stm32f4xx.c"
check_file "Core/Src/startup_stm32f407xx.s"
echo ""

echo "Checking Driver Files..."
echo "--------------------------------------"
check_dir "Drivers/CMSIS"
check_dir "Drivers/CMSIS/Device/ST/STM32F4xx"
check_dir "Drivers/CMSIS/Device/ST/STM32F4xx/Include"
check_dir "Drivers/CMSIS/Include"
check_dir "Drivers/STM32F4xx_StdPeriph_Driver"
check_dir "Drivers/STM32F4xx_StdPeriph_Driver/inc"
check_dir "Drivers/STM32F4xx_StdPeriph_Driver/src"
check_dir "Drivers/STM32_USB_OTG_Driver"
check_dir "Drivers/STM32_USB_OTG_Driver/inc"
check_dir "Drivers/STM32_USB_OTG_Driver/src"
echo ""

echo "Checking Middleware Files..."
echo "--------------------------------------"
check_dir "Middlewares/ST/STM32_USB_HOST_Library"
check_dir "Middlewares/ST/STM32_USB_HOST_Library/Core"
check_dir "Middlewares/ST/STM32_USB_HOST_Library/Core/inc"
check_dir "Middlewares/ST/STM32_USB_HOST_Library/Core/src"
check_dir "Middlewares/ST/STM32_USB_HOST_Library/Class"
check_dir "Middlewares/ST/STM32_USB_HOST_Library/Class/HID"
check_dir "Middlewares/ST/STM32_USB_HOST_Library/Class/MSC"
check_dir "Middlewares/Third_Party/fat_fs"
check_dir "Middlewares/Third_Party/fat_fs/inc"
check_dir "Middlewares/Third_Party/fat_fs/src"
echo ""

echo "Checking USB Host Files..."
echo "--------------------------------------"
check_dir "USB_HOST"
check_dir "USB_HOST/App"
check_dir "USB_HOST/Target"
check_file "USB_HOST/Target/usbh_conf.h"
check_file "USB_HOST/Target/usb_bsp.c"
echo ""

echo "Checking Documentation Files..."
echo "--------------------------------------"
check_optional "README.md"
check_file "PROJECT_INFO.md"
check_file "QUICK_START.md"
check_optional ".gitignore"
echo ""

echo "Checking Key Source Files..."
echo "--------------------------------------"
# Check critical driver sources
check_file "Drivers/STM32_USB_OTG_Driver/src/usb_core.c"
check_file "Drivers/STM32_USB_OTG_Driver/src/usb_hcd.c"
check_file "Drivers/STM32_USB_OTG_Driver/src/usb_hcd_int.c"

# Check USB Host library sources
check_file "Middlewares/ST/STM32_USB_HOST_Library/Core/src/usbh_core.c"
check_file "Middlewares/ST/STM32_USB_HOST_Library/Class/HID/src/usbh_hid_core.c"
check_file "Middlewares/ST/STM32_USB_HOST_Library/Class/MSC/src/usbh_msc_core.c"

# Check FatFS
check_file "Middlewares/Third_Party/fat_fs/src/ff.c"
echo ""

echo "Counting Source Files..."
echo "--------------------------------------"
C_FILES=$(find . -name "*.c" ! -path "*/Drivers/CMSIS/Device/ST/STM32F10x/*" ! -path "*/Drivers/CMSIS/Device/ST/STM32F2xx/*" ! -name "usb_bsp_template.c" | wc -l)
H_FILES=$(find . -name "*.h" ! -path "*/Drivers/CMSIS/Device/ST/STM32F10x/*" ! -path "*/Drivers/CMSIS/Device/ST/STM32F2xx/*" | wc -l)
S_FILES=$(find . -name "*.s" -o -name "*.S" | grep -v STM32F10x | grep -v STM32F2xx | wc -l)

echo "C source files (.c): $C_FILES"
echo "Header files (.h): $H_FILES"
echo "Assembly files (.s/.S): $S_FILES"
echo ""

echo "=========================================="
echo "Verification Summary"
echo "=========================================="
if [ $ERRORS -eq 0 ]; then
    echo "✓ Project structure is COMPLETE"
    echo "  All required files are present"
else
    echo "✗ Project structure has ERRORS"
    echo "  Missing $ERRORS required file(s)/directory(ies)"
fi

if [ $WARNINGS -gt 0 ]; then
    echo "⚠ $WARNINGS optional file(s) not found"
fi

echo ""
echo "Total files:"
echo "  - C sources: $C_FILES"
echo "  - Headers: $H_FILES"
echo "  - Assembly: $S_FILES"
echo ""

if [ $ERRORS -eq 0 ]; then
    echo "✓ Ready to import into STM32CubeIDE"
    echo ""
    echo "Next steps:"
    echo "  1. Open STM32CubeIDE"
    echo "  2. File → Import → Existing Projects into Workspace"
    echo "  3. Browse to: $PROJECT_DIR"
    echo "  4. Click Finish"
    echo "  5. Build and Run!"
    exit 0
else
    echo "⚠ Please resolve missing files before importing"
    exit 1
fi
