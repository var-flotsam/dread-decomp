#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CPullOffGrapplePointComponent.h"
#include "game/CTimelineComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// A listener on a counted link; on destruction it detaches itself from the link's target, the timeline component it
// listens to (TimelineListener, whose destructor is out of line, is the same object).
struct UnkTimelineListener {  // vtable g_unk_7101a77000
    void** vtable;
    u8 pad_0x8[0x10];
    WeakHandle* link;  // 0x18

    ~UnkTimelineListener() {
        vtable = &g_unk_7101a77000[2];
        if (WeakHandle* l = link) {
            bool held = true;
            if (UnkWeakTarget* owner = l->target) {
                fn_7100a2d4d0(owner, this);
                l = link;
                held = l != nullptr;
            }
            if (held && --l->ref_count == 0)
                l->vf_0x10();
        }
    }
};
static_assert(sizeof(UnkTimelineListener) == 0x20, "UnkTimelineListener layout");
