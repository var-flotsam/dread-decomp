#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/GUI/CList.h"
#include "game/GUI/UnkListLink_l200790.h"
#include "types.h"

struct UnkStruct_71011ff97c;

struct UnkList_l200790 {
    u8 pad_0x0[0x1c8];
    u32 count;  // 0x1c8
    u8 pad_0x1cc[0x4];
    UnkListLink_l200790* head;  // 0x1d0
    u8 pad_0x1d8[0x60];
    s32 visible;  // 0x238
    s32 first;  // 0x23c
    s32 last;  // 0x240
    s32 selected;  // 0x244
    s32 previous;  // 0x248

    UnkListLink_l200790* LinkAt(u32 index) {
        UnkListLink_l200790* link = head;
        for (u32 i = 0; i < index; ++i)
            link = link->next;
        return link;
    }
    // The link at `index`, or null past the end.
    UnkListLink_l200790* FindLink(u32 index) {
        u32 n = count;
        if (index < n) {
            UnkListLink_l200790* const* at = &head;
            for (;;) {
                UnkListLink_l200790* link = *at;
                if (index == 0)
                    return link;
                at = &link->next;
                --n;
                --index;
                if (n == 0)
                    break;
            }
        }
        return nullptr;
    }
    void Apply(bool quiet) { fn_71011ff97c(reinterpret_cast<UnkStruct_71011ff97c*>(this), quiet); }
};
static_assert(__builtin_offsetof(UnkList_l200790, previous) == 0x248, "layout");
