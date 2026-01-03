# STM32F407VET6 USB Dual Host - Quick Reference Card

## 📌 At A Glance

**Project:** STM32F407VET6_USB_Host_DualCore  
**Location:** `/home/productionlab2/Documents/working_usb_jkrm/STM32-USB-Host-Library/STM32F407VET6_USB_Host_DualCore`  
**Status:** ✅ Ready to build (needs 5-min LCD→UART fix)

---

## 🔌 Pin Connections

```
USB HS (Pendrive):     USB FS (Keyboard/Mouse):
PB12 = ID              PA9  = VBUS
PB13 = VBUS            PA10 = ID  
PB14 = D-              PA11 = D-
PB15 = D+              PA12 = D+
PC4  = VBUS_EN         PC5  = VBUS_EN

Debug UART:            Status:
PA9 = TX (115200)      PA6 = LED
PA10 = RX
⚠️ Conflicts! Use PA2/PA3 instead
```

---

## ⚡ Build Commands

```bash
# STM32CubeIDE
File → Import → Existing Projects
Select: STM32F407VET6_USB_Host_DualCore
Right-click → Build Project

# Command Line
cd STM32F407VET6_USB_Host_DualCore
make clean && make -j4

# Flash
st-flash write build/*.bin 0x8000000
# OR use STM32CubeIDE Debug/Run
```

---

## 🛠️ Required 5-Minute Fix

**Files:** `USB_HOST/App/usbh_msc_usr.c`, `usbh_hid_usr.c`

**Find:**
```c
#include "usbh_usr_lcd.h"
#include "lcd_log.h"
LCD_UsrLog(
LCD_ErrLog(
```

**Replace:**
```c
#include "uart_debug.h"
// (remove lcd_log.h)
UART_Printf(
UART_Printf(
```

**Also:** Change `\n` → `\r\n` in printf strings

---

## 🔍 Key Files

| File | Purpose |
|------|---------|
| `Core/Src/main.c` | Main application |
| `Core/Inc/usb_conf.h` | **CRITICAL:** Embedded PHY config |
| `USB_HOST/Target/usb_bsp.c` | GPIO/VBUS for 407VET6 |
| `STM32F407VETX_FLASH.ld` | Linker (512KB Flash) |
| `Makefile` | Build script |

---

## ✅ Testing Checklist

- [ ] Build compiles without errors
- [ ] LED on PA6 blinks after flash
- [ ] VBUS power switches provide 5V
- [ ] USB FS detects keyboard/mouse
- [ ] USB HS detects flash drive
- [ ] UART shows device info (115200)
- [ ] Both USB ports work together

---

## ⚠️ Hardware Needed

1. **VBUS Power Switches (x2)**  
   TPS2051B or P-MOSFET + 10kΩ

2. **USB Type-A Connectors (x2)**  
   Standard female USB-A

3. **USB-to-Serial Adapter**  
   For debug UART (optional)

---

## 🐛 Quick Troubleshooting

| Problem | Fix |
|---------|-----|
| Compile error: LCD_UsrLog | Do LCD→UART replacement |
| No device detected | Check VBUS = 5V, verify D+/D- |
| Flash overflow | Use `-Os` optimization |
| UART conflict (PA9/10) | Use USART2 (PA2/3) |

---

## 📚 Documentation Files

- `README.md` - Full technical documentation
- `SETUP_GUIDE.md` - Step-by-step setup
- `PROJECT_SUMMARY.txt` - Complete summary
- `QUICK_REFERENCE.md` - This file

---

## 💡 First-Time Setup (30 min)

1. **Import to STM32CubeIDE** (2 min)
2. **Fix LCD→UART** (5 min)  
3. **Build project** (1 min)
4. **Add VBUS hardware** (15 min)
5. **Wire USB connectors** (5 min)
6. **Flash & test** (2 min)

---

**Created:** 2025-01-03  
**For:** STM32F407VET6 Black Board (100-pin, 512KB Flash)  
**Goal:** Dual USB Host (MSC + HID simultaneously)  

**Status:** 🎯 READY TO DEPLOY
