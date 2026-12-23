#include "remote.h"

static const Command keypad[] = {
    Cmd1, Cmd2, Cmd3, Cmd4, Cmd5, Cmd6, Cmd7, Cmd8, Cmd9, CmdGuide, Cmd0, CmdInfo,
};
static const Command tools[] = {
    CmdInput, CmdSettings, CmdQ_Menu, CmdGuide, CmdInfo, CmdExit, CmdBack, CmdTV_Radio,
    CmdPower, CmdMute,
};
static const Command direct[2][4] = {
    {CmdCh_up, CmdCh_down, CmdVol_down, CmdVol_up},
    {CmdUp, CmdDown, CmdLeft, CmdRight},
};

static int direction(InputKey key) {
    switch(key) {
    case InputKeyUp: return 0;
    case InputKeyDown: return 1;
    case InputKeyLeft: return 2;
    case InputKeyRight: return 3;
    default: return -1;
    }
}

static void cancel_hold(RemoteState* s, Action* a) {
    if(s->held_key >= 0) {
        a->stop = true;
        s->held_key = -1;
    }
}

Action remote_input(RemoteState* s, InputKey key, InputType type) {
    Action a = {0};
    int dir = direction(key);
    if(type == InputTypeMAX) {
        cancel_hold(s, &a);
        s->active = -1;
        s->ok_down = s->ok_armed = s->back_armed = false;
        s->grid_directions = 0;
        return a;
    }
    if(type == InputTypeRelease && dir >= 0)
        s->grid_directions &= ~(1U << dir);
    if(type == InputTypeRelease && s->held_key == (int)key) {
        cancel_hold(s, &a);
    } else if(key == InputKeyBack) {
        if(type == InputTypePress) s->back_armed = true;
        if(s->back_armed && (type == InputTypeShort || type == InputTypeLong)) {
            s->back_armed = false;
            s->ok_armed = false;
            s->ok_down = false;
            s->grid_directions = 0;
            cancel_hold(s, &a);
            s->active = -1;
            if(type == InputTypeLong) a.exit = true;
            else s->page = (s->page + 1) % 4;
        }
    } else if(key == InputKeyOk) {
        if(type == InputTypeRelease) s->ok_down = false;
        if(type == InputTypePress) {
            s->ok_down = true;
            s->ok_armed = true;
            cancel_hold(s, &a);
            if(s->page >= 2) {
                s->ok_armed = false;
                s->active = s->selected[s->page];
                a.command = (s->page == 2 ? keypad : tools)[s->active];
                a.send = true;
            }
        }
        if(s->ok_armed && (type == InputTypeLong || type == InputTypeShort)) {
            s->ok_armed = false;
            cancel_hold(s, &a);
            bool long_press = type == InputTypeLong;
            s->active = long_press ? 5 : 4;
            if(s->page == 0) a.command = long_press ? CmdPower : CmdMute;
            else a.command = long_press ? CmdBack : CmdOK;
            a.send = true;
        }
    } else {
        if(dir < 0) return a;
        if(s->page < 2 && type == InputTypePress) {
            cancel_hold(s, &a);
            s->active = dir;
            s->held_key = key;
            a.command = direct[s->page][dir];
            a.send = a.hold = true;
        } else if(s->page >= 2 && (type == InputTypePress || type == InputTypeRepeat)) {
            if(type == InputTypePress) s->grid_directions |= 1U << dir;
            if(!(s->grid_directions & (1U << dir))) return a;
            int cols = s->page == 2 ? 3 : 2;
            int rows = s->page == 2 ? 4 : 5;
            int pos = s->selected[s->page];
            int x = pos % cols, y = pos / cols;
            if(dir < 2) y = (y + rows + (dir == 0 ? -1 : 1)) % rows;
            else x = (x + cols + (dir == 2 ? -1 : 1)) % cols;
            s->selected[s->page] = y * cols + x;
            s->active = -1;
        }
    }
    return a;
}
