# Crash Twinsanity -- Nintendo Switch homebrew (NRO). Milestone 0: pipeline check.
#
# Builds directly with devKitA64 + libnx, without libnx's switch_rules (its variable names
# differed from what this Makefile expected in CI). Tools used, all shipped in devkitpro/devkita64:
#   $(DEVKITPRO)/devkitA64/bin/aarch64-none-elf-gcc   the cross compiler
#   $(DEVKITPRO)/libnx/switch.specs, include/, lib/   libnx linking and headers
#   nacptool   writes the NACP (title, author, version) file
#   elf2nro    turns the ELF into an NRO with the icon and NACP packed in

TARGET      := crash_twinsanity
SRC         := src/main.c
# Use switch/icon.jpg when it is in the repo; otherwise libnx's default icon (ships in the image).
ICON        := $(if $(wildcard icon.jpg),icon.jpg,$(DEVKITPRO)/libnx/default_icon.jpg)

APP_TITLE   := Crash Twinsanity
APP_AUTHOR  := TwinsanityEvolved
APP_VERSION := 0.0.1

CC          := $(DEVKITPRO)/devkitA64/bin/aarch64-none-elf-gcc
ARCH        := -march=armv8-a+crc+crypto -mtune=cortex-a57 -mtp=soft -fPIE

CFLAGS      := -g -O2 -Wall -ffunction-sections $(ARCH) -D__SWITCH__ -I$(DEVKITPRO)/libnx/include
LDFLAGS     := -specs=$(DEVKITPRO)/libnx/switch.specs -g $(ARCH)
LIBS        := -L$(DEVKITPRO)/libnx/lib -lnx

OBJ         := $(SRC:.c=.o)
ELF         := $(TARGET).elf
NACP        := $(TARGET).nacp
NRO         := $(TARGET).nro

.PHONY: all clean
all: $(NRO)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(ELF): $(OBJ)
	$(CC) $(LDFLAGS) $(OBJ) $(LIBS) -o $@

$(NACP):
	nacptool --create "$(APP_TITLE)" "$(APP_AUTHOR)" "$(APP_VERSION)" $@

$(NRO): $(ELF) $(NACP) $(ICON)
	elf2nro $(ELF) $(NRO) --icon=$(ICON) --nacp=$(NACP)

clean:
	rm -f $(OBJ) $(ELF) $(NACP) $(NRO)
