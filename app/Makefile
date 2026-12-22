include ../config.mk
SRC := src/main.c src/startup.c
OBJ := $(patsubst src/%.c,build/%.o,$(SRC))
LD := -T ld/app.ld -nostdlib -Wl,--gc-sections -Wl,-Map=build/app.map

all: build/app.bin

build:
	mkdir -p build build/common

build/common/%.o: ../common/src/%.c | build/common
	$(CC) $(CPU) $(CFLAGS) -c $< -o $@

build/%.o: src/%.c | build
	$(CC) $(CPU) $(CFLAGS) -c $< -o $@

build/app.elf: $(OBJ) $(COBJ)
	$(CC) $(OBJ) $(COBJ) $(LD) -o $@

build/app.bin: build/app.elf
	$(OBJCOPY) -O binary $< $@

clean:
	rm -rf build

.PHONY: clean all
