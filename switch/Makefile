# Crash Twinsanity -- Nintendo Switch homebrew (NRO). Milestone 1: the link probe.
# Builds directly with devKitA64 + libnx (no switch_rules). Links the engine's platform layer:
#   ../engine/engine/platform/platform.cpp            the shared registry
#   ../engine/engine/platform/switch/platform_switch.cpp   the Switch Platform
# Tools (all in devkitpro/devkita64): aarch64-none-elf-g++, nacptool, elf2nro.

TARGET      := crash_twinsanity
ICON        := $(if $(wildcard icon.jpg),icon.jpg,$(DEVKITPRO)/libnx/default_icon.jpg)

APP_TITLE   := Crash Twinsanity
APP_AUTHOR  := TwinsanityEvolved
APP_VERSION := 0.0.1

ENGINE      := ../engine/engine/platform
SOURCES     := src/main.cpp $(ENGINE)/platform.cpp $(ENGINE)/switch/platform_switch.cpp

CXX         := $(DEVKITPRO)/devkitA64/bin/aarch64-none-elf-g++
ARCH        := -march=armv8-a+crc+crypto -mtune=cortex-a57 -mtp=soft -fPIE

# libnx headers go in as system headers (they are not -Wextra clean); the port's own code keeps -Werror.
CXXFLAGS    := -std=c++17 -g -O2 -Wall -Wextra -Werror -ffunction-sections $(ARCH) -D__SWITCH__ \
               -isystem $(DEVKITPRO)/libnx/include -I../engine
LDFLAGS     := -specs=$(DEVKITPRO)/libnx/switch.specs -g $(ARCH)
LIBS        := -L$(DEVKITPRO)/libnx/lib -lnx

OBJ         := $(SOURCES:.cpp=.o)
ELF         := $(TARGET).elf
NACP        := $(TARGET).nacp
NRO         := $(TARGET).nro

.PHONY: all clean
all: $(NRO)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(ELF): $(OBJ)
	$(CXX) $(LDFLAGS) $(OBJ) $(LIBS) -o $@

$(NACP):
	nacptool --create "$(APP_TITLE)" "$(APP_AUTHOR)" "$(APP_VERSION)" $@

$(NRO): $(ELF) $(NACP) $(ICON)
	elf2nro $(ELF) $(NRO) --icon=$(ICON) --nacp=$(NACP)

clean:
	rm -f $(OBJ) $(ELF) $(NACP) $(NRO)
