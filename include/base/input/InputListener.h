#pragma once

// base::input::InputListener (inferred name; no reflection type, RTTI or string names it): what an object that reads the
// controllers registers with the input system (the object g_unk_7172729910 points at), held by value, 0x9a0 bytes.
// fn_71009ca9fc constructs it with its name and its buttons, fn_710119ba7c puts it in the system's list, fn_710119ae24
// takes it off and fn_710119ad3c destroys it. Each frame fn_710119b2fc adds the events of its buttons to the listeners in
// the list; the owner reads them and sets event_count back to 0. The members' names are inferred from those functions.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "types.h"

namespace base::input {

struct InputEvent {
    u32 button;      // 0x0: the button's bit
    u32 phase;       // 0x4: 1, 2 or 3, after which of the controller's three sets of bits the button is in; 2 while held
    f32 time;        // 0x8: the frame timer's time (its +0x2c)
    f32 value;       // 0xc: how far the button or stick is pushed
    u32 controller;  // 0x10: which controller sent it, 0xfe for none
};
static_assert(sizeof(InputEvent) == 0x14, "base::input::InputEvent layout");

struct InputListener {
    static const u32 kMaxEvents = 120;

    global::CRntString name;        // 0x0
    u32 buttons;                    // 0x30: the bits of the buttons it is told about
    bool heard_while_paused;        // 0x34: told also while the game is paused (fn_7100decc5c, which lua_bind::IsGamePaused asks)
    InputEvent events[kMaxEvents];  // 0x38
    u32 event_count;                // 0x998
    s32 frames_to_wait;             // 0x99c: the frames before it is told of anything; at least 1 once it is listed
};
static_assert(sizeof(InputListener) == 0x9a0, "base::input::InputListener layout");

}  // namespace base::input
