// CPlayerInfo unit: per-frame update. Counts down the pending update (running it when it reaches zero), advances
// two timers and ticks the timed entries.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "game/CPlayerInfo.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::math::CVector3D;

struct UnkPendingPos_lf0c14c {
    CVector3D pos;
    bool has;  // 0xc
};

struct UnkPlayerInfo_lf0c14c {
    u8 pad_0x0[0x90];
    u32 count;  // 0x90
    u8 pad_0x94[0x40];
    u8 pending;  // 0xd4
    u8 pad_0xd5[3];
    UnkPendingPos_lf0c14c pending_pos;  // 0xd8
    f32 pending_time;  // 0xe8
    u8 pad_0xec[8];
    bool field_0xf4;
    u8 pad_0xf5[3];
    f32 field_0xf8;
    u8 pad_0xfc[8];
    bool field_0x104;
    u8 pad_0x105[3];
    f32 field_0x108;
    u8 pad_0x10c[0x23c];
    u8 timer[0x10];  // 0x348
};
static_assert(__builtin_offsetof(UnkPlayerInfo_lf0c14c, timer) == 0x348, "layout");


static inline void* Manager_lf0c14c() {
    void* manager = g_unk_7101d47360;
    if (!manager) {
        manager = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = static_cast<UnkManager*>(manager);
    }
    return manager;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100f0c14c(UnkPlayerInfo_lf0c14c* self, f32 dt) {
    if (self->pending && !fn_7100eef674(Manager_lf0c14c())) {
        if (--self->pending == 0 && self->count == 0) {
            fn_7100f0c248(reinterpret_cast<UnkPlayerInfo_ovb0071*>(self), self->pending_pos.has ? &self->pending_pos.pos : nullptr, self->pending_time);
            self->pending = 0;
            self->pending_time = 0.0f;
            self->pending_pos = UnkPendingPos_lf0c14c();
        }
    }
    if (self->field_0xf4)
        self->field_0xf8 += dt;
    if (self->field_0x104)
        self->field_0x108 += dt;
    CPlayerInfo_TickTimedEntries(reinterpret_cast<UnkPlayerInfo_ovb0071*>(self), dt);
    fn_710002fb80(self->timer, dt);
}
