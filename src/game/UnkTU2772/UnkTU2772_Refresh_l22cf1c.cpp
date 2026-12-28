// nn::atk's unit (tools/tu_map.py unit 2772): the refresh of a stream player's data: when its cursor is in
// another state than 1 or 2 the callback hears so; otherwise every track is asked (fn_7101230254), and when one
// cannot go on all are stopped, the player leaves the registry and the callback hears that.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2772.h"
#include "types.h"

struct UnkAtkCur_l22cf1c {
    u8 pad_0x0[0x34];
    u32 state;  // 0x34
};

struct UnkAtkTrack_l22cf1c {
    u8 data[0xe0];
};

struct UnkAtkPlayer_l22cf1c;
typedef void (*UnkAtkPlayerCallback_l22cf1c)(UnkAtkPlayer_l22cf1c*, u32, void*);

struct UnkAtkPlayer_l22cf1c {
    UnkAtkTrack_l22cf1c tracks[2];
    u8 pad_0x1c0[4];
    s32 count;  // 0x1c4
    UnkAtkPlayerCallback_l22cf1c callback;  // 0x1c8
    void* user;  // 0x1d0
    u8 active;  // 0x1d8
    u8 flags[2];  // 0x1d9
    u8 pad_0x1db[5];
    UnkAtkCur_l22cf1c* cur;  // 0x1e0
};
static_assert(__builtin_offsetof(UnkAtkPlayer_l22cf1c, count) == 0x1c4, "layout");
static_assert(__builtin_offsetof(UnkAtkPlayer_l22cf1c, cur) == 0x1e0, "layout");

struct UnkAtkRegistry_b0147;
UnkAtkRegistry_b0147* fn_710122edb0();
void fn_710122f2a0(UnkAtkRegistry_b0147* registry, UnkAtkPlayer_l22cf1c* player);
bool fn_7101230254(void* track);
void fn_7101230314(void* track);

// Whether every track can go on.
static inline bool TracksReady(UnkAtkPlayer_l22cf1c* self) {
    for (s64 i = 0; i < self->count; ++i) {
        if (!fn_7101230254(&self->tracks[i]))
            return false;
    }
    return true;
}

void fn_710122cf1c(UnkAtkListOwner* owner) {
    UnkAtkPlayer_l22cf1c* self = reinterpret_cast<UnkAtkPlayer_l22cf1c*>(owner);
    if (!self->active || !self->flags[1] || self->count < 1)
        return;
    // The original tests the cursor only after reading its state.
    if (self->cur->state - 1 > 1 && self->cur) {
        if (self->callback)
            self->callback(self, 0, self->user);
    } else {
        if (TracksReady(self))
            return;
        for (s64 i = 0; i < self->count; ++i)
            fn_7101230314(&self->tracks[i]);
        self->count = 0;
        self->active = 0;
        fn_710122f2a0(fn_710122edb0(), self);
        if (self->callback)
            self->callback(self, 3, self->user);
    }
    __builtin_memset(self->flags, 0, sizeof(self->flags));
}
