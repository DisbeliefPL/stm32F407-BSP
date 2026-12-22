CROSS_COMPILE := arm-none-eabi-
CC := $(CROSS_COMPILE)gcc
OBJCOPY := $(CROSS_COMPILE)objcopy
SIZE := $(CROSS_COMPILE)size

CPU := -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
CFLAGS := -O2 -g -Wall -Wextra -ffreestanding -fno-builtin -ffunction-sections -fdata-sections -I../common/inc
CSRC := ../common/src/usart.c
COBJ := $(patsubst ../common/src/%.c,build/common/%.o,$(CSRC))
