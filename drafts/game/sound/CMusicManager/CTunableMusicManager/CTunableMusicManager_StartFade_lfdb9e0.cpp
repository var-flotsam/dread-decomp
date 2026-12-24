// sound::CMusicManager::CTunableMusicManager's unit: asks the delayed state machine at +0x2b8 for state `kind`
// after `delay` when the manager's current state is state 3 or the request is forced (which lifts the hold),
// unless requests are held. Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct UnkMgr_0xf18;
struct UnkSmDelayed_b61;

// Requests state `id` once `delay` has run out.
void fn_7100fd0d40(UnkSmDelayed_b61& self, u32 id, f32 delay);

struct UnkMusicState_lfdb9e0 {
    u8 pad_0x0[0x10];
    s32 id;  // 0x10
};

// The manager, as far as this function reads it.
struct UnkMusicMgrView_lfdb9e0 {
    u8 pad_0x0[0x10];
    UnkMusicState_lfdb9e0* current;  // 0x10
    u8 pad_0x18[0xb4 - 0x18];
    u8 held;  // 0xb4: zero while requests are let through
    u8 pad_0xb5[0x2b8 - 0xb5];
    u8 states[1];  // 0x2b8: the delayed state machine
};
static_assert(__builtin_offsetof(UnkMusicMgrView_lfdb9e0, states) == 0x2b8, "layout");

static inline bool Either(bool a, bool b) {
    return a | b;
}

void fn_7100fdb9e0(UnkMgr_0xf18* manager, u32 kind, bool force, f32 unused, f32 delay) {
    auto* self = reinterpret_cast<UnkMusicMgrView_lfdb9e0*>(manager);
    const bool ending = self->current && self->current->id == 3;
    bool free;
    if (force) {
        self->held = 0;
        free = true;
    } else {
        free = self->held == 0;
    }
    if (Either(ending, force) && free)
        fn_7100fd0d40(reinterpret_cast<UnkSmDelayed_b61&>(self->states), kind, delay);
}
