// nn::atk unit: claims one or two voice handles at a priority, rolling back on failure, and on success
// resets the owner's playback parameters and marks it active.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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
void fn_7101230314(void* p0);

struct UnkAtkLink_l22cd08;
void fn_710120f2a4(UnkAtkLink_l22cd08* link);

// An output's mix: its volume, how it is mixed, its pans and its sends.
struct UnkAtkMix_l22cd08 {
    f32 volume;
    u32 mode;
    f32 channels[2][6];  // 0x8, not set by Initialize
    f32 pan;             // 0x38
    f32 surround_pan;
    f32 main_send;  // 0x40
    f32 fx_send[3];

    void Initialize() {
        volume = 1.0f;
        pan = 0.0f;
        surround_pan = 0.0f;
        mode = 0;
        main_send = 0.0f;
        for (u32 i = 0; i < 3; i++)
            fx_send[i] = 0.0f;
    }
};
static_assert(sizeof(UnkAtkMix_l22cd08) == 0x50, "UnkAtkMix_l22cd08 layout");

struct UnkAtkPlayer_l22f020;  // the player as its pool sees it (UnkTU2772_Acquire_l22f020.cpp)
typedef void (*UnkAtkPlayerCallback_l22f020)(UnkAtkPlayer_l22f020* player, s32 reason, void* userData);

struct UnkAtkPlayer_l22cd08 {
    UnkAtkHandle_l230264 handles[2];
    u32 field_0x1c0;
    s32 handleCount;
    UnkAtkPlayerCallback_l22f020 callback;  // 0x1c8
    void* userData;  // 0x1d0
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
    u8 pad_0x25c[4];
    UnkAtkLink_l22cd08* link;
};
static_assert(__builtin_offsetof(UnkAtkPlayer_l22cd08, link) == 0x260, "link offset");

bool fn_710122cd08(UnkAtkPlayer_l22f020* player, s32 channels, s32 priority, UnkAtkPlayerCallback_l22f020 callback,
                   void* userData) {
    auto* self = reinterpret_cast<UnkAtkPlayer_l22cd08*>(player);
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
            fn_7101230314(&self->handles[i]);
        return false;
    }

    self->handleCount = count;
    self->field_0x1e8 = 0;
    self->field_0x1e0 = 0;
    self->field_0x1d9 = 0;
    self->field_0x1da = 0;
    self->field_0x1db = 0;
    self->field_0x1dc = 0;
    self->callback = callback;
    self->userData = userData;
    self->field_0x1ec = 1.0f;
    self->field_0x1f0 = 1.0f;
    self->field_0x1f4 = 0.0f;
    self->field_0x1f8 = 0.0f;
    self->field_0x1fc = 1.0f;
    self->field_0x200 = 0.0f;
    self->field_0x1c0 = 0;
    self->mix.Initialize();
    if (self->link != nullptr)
        fn_710120f2a4(self->link);
    self->active = true;
    return true;
}
