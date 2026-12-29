#include <switch.h>
#include <stdio.h>
#include <string.h>

#define URL_CAPACITY 512

static bool has_http_scheme(const char *url) {
    return strncmp(url, "https://", 8) == 0 || strncmp(url, "http://", 7) == 0;
}

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;

    consoleInit(NULL);
    PadState pad;
    padInitializeDefault(&pad);
    printf("SwitchSurf\n");
    printf("\nA small homebrew launcher for the built-in web applet.\n\n");
    printf("Press A to enter a URL.\n");
    printf("Press + to exit.\n\n");
    printf("This app requires an authorized homebrew environment and\n");
    printf("application-mode launch. It does not modify system firmware.\n");

    while (appletMainLoop()) {
        consoleUpdate(NULL);
        padUpdate(&pad);
        u64 keys = padGetButtonsDown(&pad);
        if (keys & KEY_PLUS) break;

        if (keys & KEY_A) {
            char url[URL_CAPACITY] = "https://example.com";
            SwkbdConfig keyboard;
            Result rc = swkbdCreate(&keyboard, 0);
            if (R_SUCCEEDED(rc)) {
                swkbdConfigMakePresetDefault(&keyboard);
                swkbdConfigSetHeaderText(&keyboard, "Enter a web address");
                swkbdConfigSetInitialText(&keyboard, url);
                swkbdConfigSetStringLenMax(&keyboard, URL_CAPACITY - 1);
                rc = swkbdShow(&keyboard, url, sizeof(url));
                swkbdClose(&keyboard);
            }

            if (R_SUCCEEDED(rc) && url[0] != '\0') {
                if (!has_http_scheme(url)) {
                    char normalized[URL_CAPACITY];
                    snprintf(normalized, sizeof(normalized), "https://%s", url);
                    strlcpy(url, normalized, sizeof(url));
                }

                WebCommonConfig config;
                rc = webPageCreate(&config, url);
                if (R_SUCCEEDED(rc)) {
                    rc = webConfigShow(&config, NULL);
                }

                if (R_FAILED(rc)) {
                    printf("\nWeb applet could not start (0x%08X).\n", rc);
                    printf("Check the supported launch mode and system setup.\n");
                    printf("Press A to try again.\n");
                    consoleUpdate(NULL);
                    bool retry = false;
                    while (appletMainLoop()) {
                        padUpdate(&pad);
                        u64 retry_keys = padGetButtonsDown(&pad);
                        if (retry_keys & KEY_PLUS) break;
                        if (retry_keys & KEY_A) {
                            retry = true;
                            break;
                        }
                    }
                    if (!retry) break;
                    printf("\x1b[8;1H\x1b[J");
                    printf("SwitchSurf\n\nPress A to enter a URL.\nPress + to exit.\n");
                    consoleUpdate(NULL);
                }
            }
        }
    }

    consoleExit(NULL);
    return 0;
}

