// Callers in CHydrogigaAIComponent's unit (tools/tu_map.py) that request a state from the component's
// small state machine at +0x14ca8 (states 0..6, "none" 7; the template of
// src/game/UnkStateMachineSetA3_b61.cpp under this file's names, with the states array addressed from
// the owner).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/UnkCountedArray.h"
#include "game/UnkSmMachine_b60.h"
#include "game/UnkTimelineCalls.h"
#include "types.h"

static inline bool FindState_A3_b64(UnkSmMachine_b60* self, u32 id, UnkSmState_b60*& out) {
    u8* storage = self->states.storage;
    // Keeps the states' address from being derived from the machine's.
    asm("" : "+r"(storage));
    UnkSmState_b60** slot;
    out = base::FindStateSlot(storage, self->states.count, id, slot) ? *slot : nullptr;
    return out != nullptr;
}

template <u32 None>
static inline void SwitchState_A3_b64(UnkSmMachine_b60* self, u32 id, UnkSmState_b60* current) {
    if (!current || current->id != id) {
        UnkSmState_b60* found;
        UnkSmState_b60* next;
        u32 enter;
        if (FindState_A3_b64(self, id, found)) {
            next = found;
            enter = true;
        } else {
            if (id != 0)
                goto done;
            enter = false;
            next = nullptr;
        }
        if (current) {
            current->vf_0x18(id);
            self->vf_0x28(self->current, next);
        }
        self->previous = self->current;
        self->current = found;
        if (enter) {
            typedef void (*EnteredFn)(UnkSmState_b60*, s32);
            s32 previous_id = self->previous ? self->previous->id : None;
            EnteredFn entered = (*reinterpret_cast<EnteredFn**>(found))[2];
            entered(next, previous_id);
            self->vf_0x20(self->previous, next);
        }
    }
done:
    self->pending = None;
}

template <u32 Last, u32 None>
static inline void RequestState_A3_b64(UnkSmMachine_b60* self, u32 id) {
    u32* pending = &self->pending;
    *pending = id;
    if (id > Last)
        return;
    if (self->busy)
        return;
    SwitchState_A3_b64<None>(self, id, self->current);
}

struct UnkHydrogigaKey_A3_b64;
extern UnkHydrogigaKey_A3_b64 g_unk_710164a0e8;  // reached through the GOT

struct UnkHydrogigaOwner_A3_b64 {
    u8 pad_0x0[0x2e8];
    UnkTimelineComponent* timeline;
};

struct UnkHydrogigaSm_A3_b64 {
    u8 pad_0x0[0x30];
    UnkHydrogigaOwner_A3_b64* owner;
    u8 pad_0x38[0x149c4 - 0x38];
    f32 timer;  // 0x149c4
    u8 pad_0x149c8[0x14ca8 - 0x149c8];
    UnkSmMachine_b60 machine;
};

#define UNK_HYDROGIGA_REQUEST_A3_B64(owner, id)                                                               \
    RequestState_A3_b64<6, 7>(&(owner)->machine, id)

// Once the timer reaches 0.5, sets g_unk_710164a0e8 to the mask of all timeline layers on the owner's
// timeline (+0x2e8) and asks for state 1.
void fn_71005c2e80(UnkHydrogigaSm_A3_b64* self, f32 dt) {
    self->timer += dt;
    if (!(self->timer >= 0.5f))
        return;
    if (UnkTimelineComponent* timeline = self->owner->timeline) {
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, reinterpret_cast<const u64*>(&g_unk_710164a0e8), &mask.id, false, -1.0f);
    }
    UNK_HYDROGIGA_REQUEST_A3_B64(self, 1);
}
