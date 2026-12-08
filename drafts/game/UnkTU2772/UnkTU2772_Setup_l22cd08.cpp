// nn::atk unit: claims one or two voice handles at a priority, rolling back on failure, and on success
// resets the owner's playback parameters and marks it active. Names and layouts are placeholders.
#include "types.h"

struct UnkAtkSlotPool;
struct UnkAtkHandle_l230264;

// The slot as this function sees it: its back link to the handle that owns it.
struct UnkAtkSlotOwner_l230264 {
    u8 pad_0x00[0xe0];
    UnkAtkHandle_l230264* owner;
};

struct UnkAtkParams_l230264 {
    f32 values[24];
};

struct UnkAtkHandle_l230264 {
    s32 priority;
    u32 field_0x4;
    f32 field_0x8;
    f32 field_0xc;
    UnkAtkParams_l230264 params;
    u64 field_0x70;
    u32 field_0x78;
    u16 field_0x7c;
    u8 field_0x7e;
    u8 pad_0x7f;
    u32 field_0x80;
    u32 field_0x84;
    u8 pad_0x88[0x20];
    u64 field_0xa8;
    u8 pad_0xb0[8];
    u64 field_0xb8;
    u8 pad_0xc0[0x18];
    UnkAtkSlotOwner_l230264* slot;
};
static_assert(__builtin_offsetof(UnkAtkHandle_l230264, slot) == 0xd8, "slot offset");

bool fn_7101230264(UnkAtkHandle_l230264* self, s32 priority);
void fn_7101230314(char* p0);

struct UnkAtkLink_l22cd08;
void fn_710120f2a4(UnkAtkLink_l22cd08* link);

struct UnkAtkPair_l22cd08 {
    u32 first;
    u32 second;
};

struct UnkAtkMix_l22cd08 {
    f32 field_0x0;
    f32 field_0x4;
    u8 pad_0x8[0x30];
    UnkAtkPair_l22cd08 field_0x38;
};

struct UnkAtkPlayer_l22cd08 {
    UnkAtkHandle_l230264 handles[2];
    u32 field_0x1c0;
    s32 handleCount;
    u64 field_0x1c8;
    u64 field_0x1d0;
    bool active;
    u8 field_0x1d9;
    u8 field_0x1da;
    u8 field_0x1db;
    u8 field_0x1dc;
    u8 pad_0x1dd[3];
    u64 field_0x1e0;
    u32 field_0x1e8;
    f32 field_0x1ec;
    f32 field_0x1f0;
    f32 field_0x1f4;
    f32 field_0x1f8;
    f32 field_0x1fc;
    f32 field_0x200;
    u8 pad_0x204[8];
    UnkAtkMix_l22cd08 mix;
    UnkAtkPair_l22cd08 field_0x24c;
    UnkAtkPair_l22cd08 field_0x254;
    u8 pad_0x25c[4];
    UnkAtkLink_l22cd08* link;
};
static_assert(__builtin_offsetof(UnkAtkPlayer_l22cd08, link) == 0x260, "link offset");

bool fn_710122cd08(UnkAtkPlayer_l22cd08* self, s32 channels, s32 priority, u64 arg0, u64 arg1) {
    s32 count = channels > 1 ? channels : 1;
    count = count < 2 ? count : 2;
    self->handleCount = 0;

    s32 claimed = 0;
    for (; claimed < count; claimed++) {
        if (!fn_7101230264(&self->handles[claimed], priority))
            break;
    }

    if (claimed != count) {
        for (s32 i = 0; i < claimed; i++)
            fn_7101230314(reinterpret_cast<char*>(&self->handles[i]));
        return false;
    }

    self->handleCount = count;
    self->field_0x1e8 = 0;
    self->field_0x1e0 = 0;
    self->field_0x1d9 = 0;
    self->field_0x1da = 0;
    self->field_0x1db = 0;
    self->field_0x1dc = 0;
    self->field_0x1c8 = arg0;
    self->field_0x1d0 = arg1;
    self->field_0x1ec = 1.0f;
    self->field_0x1f0 = 1.0f;
    self->field_0x1f4 = 0.0f;
    self->field_0x1f8 = 0.0f;
    self->field_0x1fc = 1.0f;
    self->field_0x200 = 0.0f;
    self->field_0x1c0 = 0;
    self->mix.field_0x0 = 1.0f;
    self->mix.field_0x4 = 0.0f;
    self->mix.field_0x38 = UnkAtkPair_l22cd08();
    self->field_0x24c = UnkAtkPair_l22cd08();
    self->field_0x254 = UnkAtkPair_l22cd08();
    if (self->link != nullptr)
        fn_710120f2a4(self->link);
    self->active = true;
    return true;
}
