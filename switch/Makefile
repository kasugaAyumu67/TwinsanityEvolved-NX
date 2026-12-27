# Crash Twinsanity -- Nintendo Switch homebrew (NRO). Milestone 0: pipeline check.
# Builds with devKitPro's devkitA64 + libnx (devkitpro/devkita64 container in CI).
# Output: crash_twinsanity.nro (icon, name and version packed in by switch_rules).

TARGET      := crash_twinsanity
SOURCES     := src
ICON        := icon.jpg

APP_TITLE   := Crash Twinsanity
APP_AUTHOR  := TwinsanityEvolved
APP_VERSION := 0.0.1

include $(DEVKITPRO)/libnx/switch_rules

# Explicit default goal: do not rely on switch_rules defining one.
.DEFAULT_GOAL := all
all: $(OUTPUT).nro
