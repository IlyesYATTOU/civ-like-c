#include "launch.h"

#include <errno.h>
#include <getopt.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static int parse_int_value(const char* text, int allow_zero, int* out_value) {
    char* end = NULL;
    long value;

    if (text == NULL || out_value == NULL) {
        return 0;
    }

    errno = 0;
    value = strtol(text, &end, 10);
    if (errno != 0 || end == text || *end != '\0' || value > INT_MAX) {
        return 0;
    }

    if (allow_zero) {
        if (value < 0) {
            return 0;
        }
    } else if (value <= 0) {
        return 0;
    }

    *out_value = (int)value;
    return 1;
}

void launch_config_init(LaunchConfig* config) {
    if (config == NULL) {
        return;
    }

    config->width = 30;
    config->height = 50;
    config->turns = 200;
    config->barbarians = 3;
    config->seed = (unsigned int)time(NULL);
    config->seed_is_random = true;
    config->mode = LAUNCH_MODE_CLI;
}

void launch_print_help(const char* argv0) {
    const char* program = (argv0 != NULL && argv0[0] != '\0') ? argv0 : "civ";

    printf("Usage: %s [OPTIONS]\n", program);
    printf("\n");
    printf("Options:\n");
    printf("  -W, --width W        Map width in tiles (default: 30)\n");
    printf("  -H, --height H       Map height in tiles (default: 50)\n");
    printf("  -s, --seed N         Map generation seed (random by default)\n");
    printf("  -t, --turns N        Maximum number of turns (default: 200)\n");
    printf("  -b, --barbarians N   Initial barbarian camps (default: 3)\n");
    printf("  -m, --mode MODE      Display mode: cli or sdl (default: cli)\n");
    printf("  -h, --help           Show this help\n");
    printf("\n");
    printf("Examples:\n");
    printf("  %s --mode sdl --width 40 --height 25 --seed 12345\n", program);
    printf("  %s -m cli -t 150 -b 5\n", program);
}

LaunchParseResult launch_parse_args(int argc, char* argv[], LaunchConfig* config) {
    static struct option long_options[] = {
        {"width", required_argument, NULL, 'W'},
        {"height", required_argument, NULL, 'H'},
        {"seed", required_argument, NULL, 's'},
        {"turns", required_argument, NULL, 't'},
        {"barbarians", required_argument, NULL, 'b'},
        {"mode", required_argument, NULL, 'm'},
        {"help", no_argument, NULL, 'h'},
        {NULL, 0, NULL, 0}
    };
    int option;

    if (config == NULL) {
        return LAUNCH_PARSE_INVALID;
    }

    launch_config_init(config);

    optind = 1;
    opterr = 0;

    while ((option = getopt_long(argc, argv, "W:H:s:t:b:m:h", long_options, NULL)) != -1) {
        switch (option) {
            case 'W':
                if (!parse_int_value(optarg, false, &config->width)) {
                    return LAUNCH_PARSE_INVALID;
                }
                break;
            case 'H':
                if (!parse_int_value(optarg, false, &config->height)) {
                    return LAUNCH_PARSE_INVALID;
                }
                break;
            case 's': {
                int seed_value = 0;
                if (!parse_int_value(optarg, true, &seed_value)) {
                    return LAUNCH_PARSE_INVALID;
                }
                config->seed = (unsigned int)seed_value;
                config->seed_is_random = false;
                break;
            }
            case 't':
                if (!parse_int_value(optarg, false, &config->turns)) {
                    return LAUNCH_PARSE_INVALID;
                }
                break;
            case 'b':
                if (!parse_int_value(optarg, true, &config->barbarians)) {
                    return LAUNCH_PARSE_INVALID;
                }
                break;
            case 'm':
                if (optarg == NULL) {
                    return LAUNCH_PARSE_INVALID;
                }
                if (strcmp(optarg, "cli") == 0) {
                    config->mode = LAUNCH_MODE_CLI;
                } else if (strcmp(optarg, "sdl") == 0) {
                    config->mode = LAUNCH_MODE_SDL;
                } else {
                    return LAUNCH_PARSE_INVALID;
                }
                break;
            case 'h':
                return LAUNCH_PARSE_HELP;
            case '?':
            default:
                return LAUNCH_PARSE_INVALID;
        }
    }

    if (optind != argc) {
        return LAUNCH_PARSE_INVALID;
    }

    return LAUNCH_PARSE_OK;
}