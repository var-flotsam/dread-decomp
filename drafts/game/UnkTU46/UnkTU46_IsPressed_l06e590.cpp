// UnkTU46: tells whether an input item is held on the controller's current pad and not consumed.
// Names and layouts are placeholders.
#include "types.h"

struct UnkInputOwner_b0232_ovb0232;
struct UnkPadButtons_b0232;
bool fn_710006d7d8(UnkInputOwner_b0232_ovb0232* self, u32 item, u32 id);
s32 fn_710006e7a4(UnkPadButtons_b0232* self, s32 button);

struct UnkPadState_710006e590 {
    u64 words[5];  // 0x0
};

struct UnkTriggers_710006e590 {
    u8 field_0x0;  // 0x0
    u8 field_0x1;  // 0x1
    u8 field_0x2;  // 0x2
    u8 field_0x3;  // 0x3
    u8 pad_0x4[0x10];
};

struct UnkController_710006e590 {
    u8 pad_0x0[0x40];
    s32 field_0x40;  // 0x40
    u8 pad_0x44[0x418];
    u32 field_0x45c[0x15];  // 0x45c
    UnkPadState_710006e590 field_0x4b0;  // 0x4b0
    u8 pad_0x4d8[0x168];
    UnkPadState_710006e590 field_0x640[8];  // 0x640
    u8 pad_0x780[0xd4];
    UnkTriggers_710006e590 field_0x854[4];  // 0x854

    const UnkPadState_710006e590* GetPadState(u64 index) const {
        u32 flags = field_0x45c[index];
        if (flags & 1)
            return &field_0x640[index];
        if (flags & 2)
            return &field_0x4b0;
        return nullptr;
    }
};

bool fn_710006e590(UnkController_710006e590* self, s32 item, u32 id) {
    if (id != 0xfd && id != 0)
        return false;
    const s64 index = self->field_0x40;
    if (index < 0)
        return false;

    const u64 pad = static_cast<u32>(index);

    switch (item) {
    case 0x400000:
        if (!self->field_0x854[index].field_0x0)
            return false;
        break;
    case 0x800000:
        if (!self->field_0x854[index].field_0x1)
            return false;
        break;
    case 0x1000000:
        if (!self->field_0x854[index].field_0x2)
            return false;
        break;
    case 0x2000000:
        if (!self->field_0x854[index].field_0x3)
            return false;
        break;
    case -1: {
        const UnkPadState_710006e590* state = self->GetPadState(pad);
        if (!state || !state->words[0])
            return false;
        break;
    }
    case 0x4000000: {
        const UnkPadState_710006e590* state = self->GetPadState(pad);
        if (!state || !(state->words[0] & 0x5000))
            return false;
        break;
    }
    case 0x8000000: {
        const UnkPadState_710006e590* state = self->GetPadState(pad);
        if (!state || !(state->words[0] & 0xa000))
            return false;
        break;
    }
    default: {
        const UnkPadState_710006e590* state = self->GetPadState(pad);
        if (!state)
            return false;
        s32 bit = fn_710006e7a4(reinterpret_cast<UnkPadButtons_b0232*>(self), item);
        if (!(state->words[bit / 64] & (1ull << (bit % 64))))
            return false;
        break;
    }
    }

    return !fn_710006d7d8(reinterpret_cast<UnkInputOwner_b0232_ovb0232*>(self), item, id);
}
