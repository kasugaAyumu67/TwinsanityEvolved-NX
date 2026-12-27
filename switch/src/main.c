// Crash Twinsanity -- Switch milestone 0.
// Proves the toolchain, the icon and the packaged name. The engine port starts from here.
#include <switch.h>
#include <stdio.h>

int main(int argc, char* argv[])
{
    (void)argc; (void)argv;

    consoleInit(NULL);
    padConfigureInput(1, HidNpadStyleSet_NpadStandard);
    PadState pad;
    padInitializeDefault(&pad);

    printf("\x1b[2J");
    printf("Crash Twinsanity\n");
    printf("TwinsanityEvolved - Switch port, milestone 0\n\n");
    printf("Pipeline OK. Press + to exit.\n");

    while (appletMainLoop())
    {
        padUpdate(&pad);
        if (padGetButtonsDown(&pad) & HidNpadButton_Plus)
            break;
        consoleUpdate(NULL);
    }

    consoleExit(NULL);
    return 0;
}
