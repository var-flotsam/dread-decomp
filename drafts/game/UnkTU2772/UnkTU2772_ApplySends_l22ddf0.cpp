// nn::atk unit 2772: copies a player's send settings (an enabled flag, one flag per bus and two tables of
// gains sized by the output) into its voice's current state, raising the dirty flag for whatever changed.
// Names and layouts are placeholders.
#include "types.h"

// A sized array of flags.
struct UnkAtkFlags_l22ddf0 {
    u8* data;
    s32 count;
};

struct UnkAtkSendA_l22db9c {
    u8 pad_0x0[0xc0];
    u8 enabled;                 // 0xc0
    UnkAtkFlags_l22ddf0 buses;  // 0xc8
};

struct UnkAtkSendB_l22db9c {
    f32 gains[2][24];  // 0x0, the two tables one after the other
};

struct UnkAtkSendState_l22db9c {
    f32 gains[2][24];           // 0x0
    u8 enabled;                 // 0xc0
    UnkAtkFlags_l22ddf0 buses;  // 0xc8
};

struct UnkAtkOutput_l22db9c {
    virtual void vf_0x0();
    virtual s32 GetBusCount();
    virtual s32 GetChannelCount();
};

struct UnkAtkPlayer_l22db9c {
    u8 pad_0x0[0x1e8];
    u16 dirty;
    u8 pad_0x1ea[0x96];
    UnkAtkOutput_l22db9c* output;
};
static_assert(__builtin_offsetof(UnkAtkPlayer_l22db9c, output) == 0x280, "output offset");

void fn_710122ddf0(UnkAtkPlayer_l22db9c* self, const UnkAtkSendA_l22db9c* a, const UnkAtkSendB_l22db9c* b,
                   UnkAtkSendState_l22db9c* state) {
    const u8 enabled = a->enabled;
    if ((enabled != 0) != (state->enabled != 0)) {
        state->enabled = enabled;
        self->dirty |= 8;
    }
    if (!state->enabled)
        return;

    const s32 newCount = a->buses.count;
    const s32 oldCount = state->buses.count;
    const s32 busCount = oldCount < newCount ? oldCount : newCount;
    for (s32 i = 0; i < busCount; ++i) {
        const u8 on = a->buses.data[i];
        u8& current = state->buses.data[i];
        if ((on != 0) != (current != 0)) {
            current = on;
            self->dirty |= 8;
        }
    }

    const s32 channelCount = self->output->GetChannelCount();
    const s32 gainCount = self->output->GetBusCount() * channelCount;
    for (s32 table = 0; table < 2; ++table) {
        const f32* gains = b->gains[table];
        f32* current = state->gains[table];
        for (s32 i = 0; i < gainCount; ++i) {
            if (gains[i] != current[i]) {
                current[i] = gains[i];
                self->dirty |= 8;
            }
        }
    }
}
