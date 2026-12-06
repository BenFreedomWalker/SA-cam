# SA-cam: 32-bit ASI plugins for classic GTA III and Vice City.
# Toolchain: MSYS2 MinGW-w64 i686 GCC. No Visual Studio required.

CC       = i686-w64-mingw32-gcc
HOSTCC   ?= gcc
CFLAGS   ?= -O2 -Wall -Wextra -Wpedantic
CPPFLAGS += -Isrc
LDFLAGS  += -shared -static-libgcc -Wl,--kill-at
LDLIBS   += -luser32 -lkernel32

BUILD := build
COMMON := src/common/camera_math.c src/common/config.c
GTA3_ONLY := src/game/gta3_exe.c
GTA3_LIBS := -ladvapi32
PLUGIN := src/plugin.c

.PHONY: all gta3 vicecity clean test check-toolchain

all: gta3 vicecity

gta3: $(BUILD)/GTA3Cam.asi
vicecity: $(BUILD)/ViceCityCam.asi

$(BUILD):
	mkdir -p $@

$(BUILD)/GTA3Cam.asi: $(PLUGIN) $(COMMON) $(GTA3_ONLY) src/common/camera_math.h src/common/config.h src/game/gta3_exe.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -DGAME_GTA3=1 $(PLUGIN) $(COMMON) $(GTA3_ONLY) $(LDFLAGS) -o $@ $(LDLIBS) $(GTA3_LIBS)

$(BUILD)/ViceCityCam.asi: $(PLUGIN) $(COMMON) src/common/camera_math.h src/common/config.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -DGAME_VICECITY=1 $(PLUGIN) $(COMMON) $(LDFLAGS) -o $@ $(LDLIBS)

check-toolchain:
	@command -v $(CC) >/dev/null 2>&1 || { echo "Missing $(CC). Install the MSYS2 i686 MinGW-w64 GCC toolchain."; exit 1; }
	@$(CC) -dumpmachine

test: | $(BUILD)
	$(HOSTCC) -std=c11 -Wall -Wextra -Wpedantic -Isrc tests/camera_math_test.c src/common/camera_math.c src/game/gta3_exe.c -lm -o $(BUILD)/camera_math_test
	$(BUILD)/camera_math_test

clean:
	rm -rf $(BUILD)
