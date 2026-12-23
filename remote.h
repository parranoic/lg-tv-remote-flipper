#pragma once
#include <input/input.h>
#include "generated/commands.h"

typedef struct {
    uint8_t page;
    uint8_t selected[4];
    int8_t active;
    int8_t held_key;
    uint8_t grid_directions;
    bool ok_down;
    bool ok_armed;
    bool back_armed;
} RemoteState;

typedef struct {
    bool stop;
    bool send;
    bool hold;
    bool exit;
    Command command;
} Action;

Action remote_input(RemoteState* state, InputKey key, InputType type);
