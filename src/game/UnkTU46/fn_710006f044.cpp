// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkInputOwner_b0232_ovb0232;
bool fn_710006d7d8(UnkInputOwner_b0232_ovb0232* self, u32 item, u32 id);

struct UnkPadState_710006f044 {
    u64 field_0x0;  // 0x0
    u8 pad_0x8[0x20];
};

struct UnkController_710006f044 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual bool vf_0x30(u32 item, u32 id);
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78(float* x, float* y, u32 id);
    virtual void vf_0x80(float* x, float* y, u32 id);

    u8 pad_0x8[0x38];
    s32 field_0x40;  // 0x40
    u8 pad_0x44[0x418];
    u32 field_0x45c[0x15];  // 0x45c
    UnkPadState_710006f044 field_0x4b0;  // 0x4b0
    u8 pad_0x4d8[0x168];
    UnkPadState_710006f044 field_0x640[8];  // 0x640

    const UnkPadState_710006f044* GetPadState(u32 index) const {
        u32 flags = field_0x45c[index];
        if (flags & 1)
            return &field_0x640[index];
        if (flags & 2)
            return &field_0x4b0;
        return nullptr;
    }
};

static inline float ButtonAxis_710006f044(u64 buttons, u64 positive, u64 negative) {
    if (buttons & positive)
        return 1.0f;
    if (buttons & negative)
        return -1.0f;
    return 0.0f;
}

float fn_710006f044(UnkController_710006f044* self, u32 item, u32 id) {
    if (id != 0xfd && id != 0)
        return 0.0f;
    s32 index = self->field_0x40;
    if (index < 0)
        return 0.0f;
    if ((item >> 20) == 0)
        return self->vf_0x30(item, id) ? 1.0f : 0.0f;

    float value = 0.0f;
    if (item == 0x400000 || item == 0x800000) {
        float x = 0.0f;
        float y = 0.0f;
        self->vf_0x78(&x, &y, id);
        value = item == 0x400000 ? x : y;
    }

    switch (item) {
    case 0x1000000:
    case 0x2000000: {
        float x = 0.0f;
        float y = 0.0f;
        self->vf_0x80(&x, &y, id);
        value = item == 0x1000000 ? x : y;
        break;
    }
    case 0x4000000:
        if (const UnkPadState_710006f044* state = self->GetPadState(index))
            value = ButtonAxis_710006f044(state->field_0x0, 0x4000, 0x1000);
        break;
    case 0x8000000:
        if (const UnkPadState_710006f044* state = self->GetPadState(index))
            value = ButtonAxis_710006f044(state->field_0x0, 0x2000, 0x8000);
        break;
    default:
        break;
    }

    if (value != 0.0f && fn_710006d7d8(reinterpret_cast<UnkInputOwner_b0232_ovb0232*>(self), item, id))
        value = 0.0f;
    return value;
}
