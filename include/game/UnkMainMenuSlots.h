#pragma once

// The game manager's "MAINMENU" mode (fn_7100deab70) and its three save slots, as the main menu's buttons
// and compositions (src/game/GUI) read them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkEntryData_b0235.h"
#include "game/UnkTU2553.h"
#include "types.h"

// One save slot: its property bag, then its entry data.
struct UnkMenuSaveSlot {
    u8 bag[0x88];
    UnkEntryData_b0235 entry;  // 0x88
    bool is_new;               // 0x138: the slot was just created
    u8 pad_0x139[0x7];
};
static_assert(sizeof(UnkMenuSaveSlot) == 0x140, "");
static_assert(__builtin_offsetof(UnkMenuSaveSlot, is_new) == 0x138, "");

struct UnkMainMenuMode : UnkNamedMode {
    u8 pad_0x50[0x28];
    UnkMenuSaveSlot slot0;  // 0x78
    UnkMenuSaveSlot slot1;  // 0x1b8
    UnkMenuSaveSlot slot2;  // 0x2f8

    // A save slot; numbers out of range give the first one.
    UnkMenuSaveSlot& GetSlot(s8 slot) {
        switch (slot) {
        case 0:
            return slot0;
        case 1:
            return slot1;
        case 2:
            return slot2;
        default:
            return slot0;
        }
    }
};

// A save slot's entry, copied out of line (fn_7100afa4c0); only its name needs destroying.
struct UnkSaveSlotEntryCopy {
    alignas(8) u8 storage[sizeof(UnkEntryData_b0235)];

    explicit UnkSaveSlotEntryCopy(const UnkEntryData_b0235& other) { fn_7100afa4c0(Data(), &other); }
    ~UnkSaveSlotEntryCopy() { Data()->name.~CRntString(); }
    UnkEntryData_b0235* Data() { return reinterpret_cast<UnkEntryData_b0235*>(storage); }
    bool IsUsed() { return reinterpret_cast<const bool&>(Data()->bytes[0]); }
};
