// Unit 1176 (near CCentralUnitComponent): picks a level and a scale for the caller, from a float
// list when it has entries, otherwise from the sub-area manager, the animation and the current mode.
// Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "game/CBossAIComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkFloatList_b46a1.h"
#include "game/UnkModeFlags.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU39.h"
#include "types.h"

struct UnkAnimHolder_l7724c4 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;
};

struct UnkAnimLink_l7724c4 {
    u8 pad_0x0[0x10];
    UnkAnimHolder_l7724c4* holder;
};

struct UnkState_l7724c4 {
    u8 pad_0x0[0x10];
    u32 mode;
};

struct UnkOwner_l7724c4 {
    u8 pad_0x0[0x40];
    UnkState_l7724c4* state;
    u8 pad_0x48[0x6d8 - 0x48];
    UnkAnimLink_l7724c4* link;
    u8 pad_0x6e0[0x7f8 - 0x6e0];
    UnkFloatList_b46a1 levels;
};
static_assert(__builtin_offsetof(UnkOwner_l7724c4, levels) == 0x7f8, "UnkOwner_l7724c4 layout");

static inline void* Manager_l7724c4() {
    void* manager = g_unk_7101d47360;
    if (!manager) {
        manager = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = static_cast<UnkManager*>(manager);
    }
    return manager;
}

static inline void PickFromMode_l7724c4(UnkOwner_l7724c4* self, f32* level, f32* scale) {
    if (fn_7100eea7b0(Manager_l7724c4())) {
        UnkAnimLink_l7724c4* link = self->link;
        bool playing = link && link->holder && link->holder->animation &&
                       fn_710117ae38(link->holder->animation, 0xfdb7674f7fae04eaULL, false);
        if (!playing && self->state) {
            u32 mode = self->state->mode;
            if (mode == 1 || mode == 2 || mode == 6) {
                *level = 1.0f;
                *scale = 1.0f;
            } else if (mode >= 3 && mode <= 5) {
                *level = 0.7f;
                *scale = 1.0f;
            }
        }
    } else {
        UnkModeFlags* flags = g_unk_71726bc570;
        if (flags->field_0xb8 && (flags->field_0x100 | 8) == 0xb) {
            *level = 0.7f;
            *scale = 1.0f;
        }
    }
}

void fn_71007724c4(UnkOwner_l7724c4* self, f32* level, f32* scale) {
    *level = 0.0f;
    *scale = 1.0f;
    if (self->levels.count == 0) {
        PickFromMode_l7724c4(self, level, scale);
    } else {
        *level = fn_7100030dec(&self->levels);
        *scale = 1.0f;
    }
}
