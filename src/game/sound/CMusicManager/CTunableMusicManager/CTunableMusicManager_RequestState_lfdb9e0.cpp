// sound::CMusicManager::CTunableMusicManager's unit: asks the state machine at +0x2b8 for state `kind` after
// `delay` when the current state is state 3 or `force` is set (which clears the hold), unless requests are held.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkMgr_0xf18;
struct UnkSmDelayed_b61;

void fn_7100fd0d40(UnkSmDelayed_b61& self, u32 id, f32 delay);

struct UnkMusicState_lfdb9e0 {
    u8 pad_0x0[0x10];
    s32 id;  // 0x10
};

struct UnkMusicMgrView_lfdb9e0 {
    u8 pad_0x0[0x10];
    UnkMusicState_lfdb9e0* current;  // 0x10
    u8 pad_0x18[0xb4 - 0x18];
    u8 held;  // 0xb4
    u8 pad_0xb5[0x2b8 - 0xb5];
    u8 states[1];  // 0x2b8
};
static_assert(__builtin_offsetof(UnkMusicMgrView_lfdb9e0, states) == 0x2b8, "layout");

static inline bool Either(bool a, bool b) {
    return a | b;
}

static inline bool Both(bool a, bool b) {
    return a && b;
}

void fn_7100fdb9e0(UnkMgr_0xf18* manager, u32 kind, bool force, f32 unused, f32 delay) {
    auto* self = reinterpret_cast<UnkMusicMgrView_lfdb9e0*>(manager);
    const bool in_state_3 = self->current && self->current->id == 3;
    if (force)
        self->held = 0;
    if (Both(Either(in_state_3, force), self->held == 0))
        fn_7100fd0d40(reinterpret_cast<UnkSmDelayed_b61&>(self->states), kind, delay);
}
