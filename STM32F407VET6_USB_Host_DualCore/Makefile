######################################
# target
######################################
TARGET = STM32F407VET6_USB_Host_DualCore

######################################
# building variables
######################################
# debug build?
DEBUG = 1
# optimization
OPT = -Og

#######################################
# paths
#######################################
# Build path
BUILD_DIR = build

######################################
# source
######################################
# C sources
C_SOURCES =  \
Core/Src/main.c \
Core/Src/stm32f4xx_it.c \
Core/Src/system_stm32f4xx.c \
Core/Src/uart_debug.c \
USB_HOST/Target/usb_bsp.c \
Drivers/STM32F4xx_StdPeriph_Driver/src/stm32f4xx_rcc.c \
Drivers/STM32F4xx_StdPeriph_Driver/src/stm32f4xx_gpio.c \
Drivers/STM32F4xx_StdPeriph_Driver/src/stm32f4xx_usart.c \
Drivers/STM32F4xx_StdPeriph_Driver/src/stm32f4xx_tim.c \
Drivers/STM32F4xx_StdPeriph_Driver/src/stm32f4xx_exti.c \
Drivers/STM32F4xx_StdPeriph_Driver/src/stm32f4xx_syscfg.c \
Drivers/STM32F4xx_StdPeriph_Driver/src/misc.c \
Drivers/STM32_USB_OTG_Driver/src/usb_core.c \
Drivers/STM32_USB_OTG_Driver/src/usb_hcd.c \
Drivers/STM32_USB_OTG_Driver/src/usb_hcd_int.c \
Middlewares/ST/STM32_USB_HOST_Library/Core/src/usbh_core.c \
Middlewares/ST/STM32_USB_HOST_Library/Core/src/usbh_hcs.c \
Middlewares/ST/STM32_USB_HOST_Library/Core/src/usbh_stdreq.c \
Middlewares/ST/STM32_USB_HOST_Library/Core/src/usbh_ioreq.c \
Middlewares/ST/STM32_USB_HOST_Library/Class/MSC/src/usbh_msc_core.c \
Middlewares/ST/STM32_USB_HOST_Library/Class/MSC/src/usbh_msc_scsi.c \
Middlewares/ST/STM32_USB_HOST_Library/Class/MSC/src/usbh_msc_bot.c \
Middlewares/ST/STM32_USB_HOST_Library/Class/MSC/src/usbh_msc_fatfs.c \
Middlewares/ST/STM32_USB_HOST_Library/Class/HID/src/usbh_hid_core.c \
Middlewares/ST/STM32_USB_HOST_Library/Class/HID/src/usbh_hid_mouse.c \
Middlewares/ST/STM32_USB_HOST_Library/Class/HID/src/usbh_hid_keybd.c \
Middlewares/Third_Party/fat_fs/src/ff.c \
Middlewares/Third_Party/fat_fs/src/diskio.c \
Middlewares/Third_Party/fat_fs/src/option/cc932.c

# ASM sources
ASM_SOURCES =  \
Core/Src/startup_stm32f407xx.s

#######################################
# binaries
#######################################
PREFIX = arm-none-eabi-
# The gcc compiler bin path can be either defined in make command via GCC_PATH variable (> make GCC_PATH=xxx)
# either it can be added to the PATH environment variable.
ifdef GCC_PATH
CC = $(GCC_PATH)/$(PREFIX)gcc
AS = $(GCC_PATH)/$(PREFIX)gcc -x assembler-with-cpp
CP = $(GCC_PATH)/$(PREFIX)objcopy
SZ = $(GCC_PATH)/$(PREFIX)size
else
CC = $(PREFIX)gcc
AS = $(PREFIX)gcc -x assembler-with-cpp
CP = $(PREFIX)objcopy
SZ = $(PREFIX)size
endif
HEX = $(CP) -O ihex
BIN = $(CP) -O binary -S

#######################################
# CFLAGS
#######################################
# cpu
CPU = -mcpu=cortex-m4

# fpu
FPU = -mfpu=fpv4-sp-d16

# float-abi
FLOAT-ABI = -mfloat-abi=hard

# mcu
MCU = $(CPU) -mthumb $(FPU) $(FLOAT-ABI)

# macros for gcc
# AS defines
AS_DEFS =

# C defines
C_DEFS =  \
-DUSE_STDPERIPH_DRIVER \
-DSTM32F40_41xxx \
-DUSE_USB_OTG_HS \
-DUSE_USB_OTG_FS \
-DUSE_EMBEDDED_PHY \
-DUSE_HOST_MODE

# AS includes
AS_INCLUDES =

# C includes
C_INCLUDES =  \
-ICore/Inc \
-IUSB_HOST/App \
-IUSB_HOST/Target \
-IDrivers/CMSIS/Include \
-IDrivers/CMSIS/Device/ST/STM32F4xx/Include \
-IDrivers/STM32F4xx_StdPeriph_Driver/inc \
-IDrivers/STM32_USB_OTG_Driver/inc \
-IMiddlewares/ST/STM32_USB_HOST_Library/Core/inc \
-IMiddlewares/ST/STM32_USB_HOST_Library/Class/MSC/inc \
-IMiddlewares/ST/STM32_USB_HOST_Library/Class/HID/inc \
-IMiddlewares/Third_Party/fat_fs/inc

# compile gcc flags
ASFLAGS = $(MCU) $(AS_DEFS) $(AS_INCLUDES) $(OPT) -Wall -fdata-sections -ffunction-sections

CFLAGS = $(MCU) $(C_DEFS) $(C_INCLUDES) $(OPT) -Wall -fdata-sections -ffunction-sections

ifeq ($(DEBUG), 1)
CFLAGS += -g -gdwarf-2
endif

# Generate dependency information
CFLAGS += -MMD -MP -MF"$(@:%.o=%.d)"

#######################################
# LDFLAGS
#######################################
# link script
LDSCRIPT = STM32F407VETX_FLASH.ld

# libraries
LIBS = -lc -lm -lnosys
LIBDIR =
LDFLAGS = $(MCU) -specs=nano.specs -T$(LDSCRIPT) $(LIBDIR) $(LIBS) -Wl,-Map=$(BUILD_DIR)/$(TARGET).map,--cref -Wl,--gc-sections

# default action: build all
all: $(BUILD_DIR)/$(TARGET).elf $(BUILD_DIR)/$(TARGET).hex $(BUILD_DIR)/$(TARGET).bin

#######################################
# build the application
#######################################
# list of objects
OBJECTS = $(addprefix $(BUILD_DIR)/,$(notdir $(C_SOURCES:.c=.o)))
vpath %.c $(sort $(dir $(C_SOURCES)))
# list of ASM program objects
OBJECTS += $(addprefix $(BUILD_DIR)/,$(notdir $(ASM_SOURCES:.s=.o)))
vpath %.s $(sort $(dir $(ASM_SOURCES)))

$(BUILD_DIR)/%.o: %.c Makefile | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) -Wa,-a,-ad,-alms=$(BUILD_DIR)/$(notdir $(<:.c=.lst)) $< -o $@

$(BUILD_DIR)/%.o: %.s Makefile | $(BUILD_DIR)
	$(AS) -c $(CFLAGS) $< -o $@

$(BUILD_DIR)/$(TARGET).elf: $(OBJECTS) Makefile
	$(CC) $(OBJECTS) $(LDFLAGS) -o $@
	$(SZ) $@

$(BUILD_DIR)/%.hex: $(BUILD_DIR)/%.elf | $(BUILD_DIR)
	$(HEX) $< $@

$(BUILD_DIR)/%.bin: $(BUILD_DIR)/%.elf | $(BUILD_DIR)
	$(BIN) $< $@

$(BUILD_DIR):
	mkdir $@

#######################################
# clean up
#######################################
clean:
	-rm -fR $(BUILD_DIR)

#######################################
# dependencies
#######################################
-include $(wildcard $(BUILD_DIR)/*.d)

# *** EOF ***
