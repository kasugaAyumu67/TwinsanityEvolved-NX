// platform/switch/platform_switch.h -- the Nintendo Switch Platform (devkitA64 + libnx, aarch64, homebrew NRO).
// Milestone 1: the clock, CPU relax, libnx threads, stdio files on sdmc:/. Surface, input, audio, timers, memory maps
// and fibers are the shared Unimplemented stubs until their milestones land (graphics decision: milestone 2).
// Reached through engine/platform/host/platform.h only.
#pragma once

#include <cstdint>
#include <string>

#include "engine/platform/platform.h"

namespace ps2r::platform {

class PlatformSwitch {
public:
    static const Platform& Instance();
    static void RegisterSelf();
    static std::string ExecutablePath(std::string* err);   // "sdmc:/switch/crash_twinsanity/crash_twinsanity.nro"
};

}  // namespace ps2r::platform
