#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityGhostAura.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// A listener holding a weak handle to what it listens to; it unregisters on destruction. game/UnkWeakListener.h
// is the same object with its destructor written another way.
struct UnkHandleListener {
    void** vtable;
    u8 pad_0x8[0x10];
    WeakHandle* link;  // 0x18

    ~UnkHandleListener() {
        vtable = &g_unk_7101a22d48[2];
        if (WeakHandle* l = link) {
            if (UnkWeakTarget* target = l->target) {
                fn_710117b3f0(target, this);
                l = link;
            }
            if (l && --l->ref_count == 0)
                l->vf_0x10();
        }
    }
};
static_assert(sizeof(UnkHandleListener) == 0x20, "UnkHandleListener layout");
