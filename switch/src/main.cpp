// Crash Twinsanity -- Switch milestone 1: the link probe.
// Registers the Switch platform, reads its clock and prints it each frame. Press + to exit.
#include <switch.h>

#include <cstdio>

#include "engine/platform/platform.h"
#include "engine/platform/switch/platform_switch.h"

int main(int, char**) {
    consoleInit(NULL);

    ps2r::platform::PlatformSwitch::RegisterSelf();
    const ps2r::platform::Platform& plat = ps2r::platform::Current();

    padConfigureInput(1, HidNpadStyleSet_NpadStandard);
    PadState pad;
    padInitializeDefault(&pad);

    const uint64_t start = plat.now_ns();
    while (appletMainLoop()) {
        padUpdate(&pad);
        if (padGetButtonsDown(&pad) & HidNpadButton_Plus) break;

        const double seconds = (double)(plat.now_ns() - start) / 1e9;
        printf("\x1b[2J");
        printf("Crash Twinsanity\n");
        printf("platform: %s  registered: %s\n", plat.caps.name, ps2r::platform::Registered() ? "yes" : "no");
        printf("now_ns: %llu  (%.2f s since start)\n", (unsigned long long)plat.now_ns(), seconds);
        printf("\nPress + to exit.\n");
        consoleUpdate(NULL);
    }

    consoleExit(NULL);
    return 0;
}
