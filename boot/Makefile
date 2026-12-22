include ../config.mk

SRC := src/startup.c src/main.c
OBJ := $(patsubst src/%.c,build/%.o,$(SRC))
LD := -T ld/boot.ld -nostdlib -Wl,--gc-sections -Wl,-Map=build/boot.map

all: build/boot.bin

build:
	mkdir -p build build/common

build/common/%.o: ../common/src/%.c | build/common
	$(CC) $(CPU) $(CFLAGS) -c $< -o $@

build/%.o: src/%.c | build
	$(CC) $(CPU) $(CFLAGS) -c $< -o $@

build/boot.elf: $(OBJ) $(COBJ)
	$(CC) $(OBJ) $(COBJ) $(LD) -o $@

build/boot.bin: build/boot.elf
	$(OBJCOPY) -O binary $< $@

clean:
	rm -rf build

.PHONY: clean
