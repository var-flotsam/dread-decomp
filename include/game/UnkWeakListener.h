#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityGhostAura.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// A listener that unregisters from its link's owner (fn_710117b3f0) on destruction. game/UnkHandleListener.h is
// the same object with its destructor written another way.
struct UnkWeakListener {
    void** vtable;
    u8 pad_0x8[0x10];
    WeakHandle* link;  // 0x18

    ~UnkWeakListener() {
        vtable = &g_unk_7101a22d48[2];
        if (WeakHandle* l = link) {
            bool held = true;
            if (UnkWeakTarget* target = l->target) {
                fn_710117b3f0(target, this);
                l = link;
                held = l != nullptr;
            }
            if (held && --l->ref_count == 0)
                l->vf_0x10();
        }
    }
};
static_assert(sizeof(UnkWeakListener) == 0x20, "UnkWeakListener layout");
