#ifndef LAUNCH_H
#define LAUNCH_H

#include <stdbool.h>

typedef enum {
    LAUNCH_MODE_CLI,
    LAUNCH_MODE_SDL
} LaunchMode;

typedef struct {
    int width;
    int height;
    int turns;
    int barbarians;
    unsigned int seed;
    bool seed_is_random;
    LaunchMode mode;
} LaunchConfig;

typedef enum {
    LAUNCH_PARSE_OK,
    LAUNCH_PARSE_HELP,
    LAUNCH_PARSE_INVALID
} LaunchParseResult;

void launch_config_init(LaunchConfig* config);
LaunchParseResult launch_parse_args(int argc, char* argv[], LaunchConfig* config);
void launch_print_help(const char* argv0);

#endif