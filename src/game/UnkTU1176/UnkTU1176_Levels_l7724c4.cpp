// Unit 1176 (near CCentralUnitComponent): picks a level and a scale for the caller, from the unit's float
// list when it has entries, otherwise from the sub-area manager, the animation and the current mode.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CBossAIComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkFloatList_b46a1.h"
#include "game/UnkModeFlags.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU39.h"
#include "types.h"

struct UnkCentralUnit;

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
    u32 id;
};

struct UnkOwner_l7724c4 {
    u8 pad_0x0[0x40];
    UnkState_l7724c4* state;
    u8 pad_0x48[0x6d8 - 0x48];
    UnkAnimLink_l7724c4* link;
    u8 pad_0x6e0[0x7f8 - 0x6e0];
    UnkFloatList_b46a1 levels;

    bool InState(u32 id) const { return state && state->id == id; }
    bool InStates(u32 first, u32 last) const { return state && state->id >= first && state->id <= last; }
};
static_assert(__builtin_offsetof(UnkOwner_l7724c4, levels) == 0x7f8, "UnkOwner_l7724c4 layout");

static inline UnkManager* Manager_l7724c4() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return manager;
}

void fn_71007724c4(UnkCentralUnit* unit, f32* level, f32* scale) {
    auto* self = reinterpret_cast<UnkOwner_l7724c4*>(unit);
    *level = 0.0f;
    *scale = 1.0f;
    if (self->levels.count != 0) {
        *level = fn_7100030dec(&self->levels);
        *scale = 1.0f;
    } else if (fn_7100eea7b0(Manager_l7724c4())) {
        UnkAnimLink_l7724c4* link = self->link;
        if (link && link->holder && link->holder->animation &&
            fn_710117ae38(link->holder->animation, 0xfdb7674f7fae04eaULL, false))
            return;
        if (self->InState(1) || self->InState(2) || self->InState(6)) {
            *level = 1.0f;
            *scale = 1.0f;
        } else if (self->InStates(3, 5)) {
            *level = 0.7f;
            *scale = 1.0f;
        }
    } else {
        UnkModeFlags* flags = g_unk_71726bc570;
        if (flags->field_0xb8 && (flags->field_0x100 == 3 || flags->field_0x100 == 0xb)) {
            *level = 0.7f;
            *scale = 1.0f;
        }
    }
}
