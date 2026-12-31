// base::snd::CSoundSystem's unit: constructor. Sets the vtable, constructs the sound backend member at +0x8 and
// sets the defaults of the eight sound groups.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkSoundSystemMembers;
void fn_71000f68bc(UnkSoundSystemMembers* self);

extern char g_unk_7101a1bd38[];

// The limits of two neighbouring groups.
struct UnkSoundLimitPair_l10790c {
    u32 first;
    u32 second;
};

static constexpr UnkSoundLimitPair_l10790c kUnkDefaultLimits_l10790c{6, 4};

struct UnkSoundSystem_l10790c {
    void* vtable;
    char backend[0x400890 - 0x8];           // 0x8
    f32 volumes[8];                         // 0x400890
    f32 last_played[8];                     // 0x4008b0
    f32 interval[8];                        // 0x4008d0
    u32 limit_0;                            // 0x4008f0
    UnkSoundLimitPair_l10790c limits_1_2;   // 0x4008f4
    UnkSoundLimitPair_l10790c limits_3_4;   // 0x4008fc
    UnkSoundLimitPair_l10790c limits_5_6;   // 0x400904
    u32 limit_7;                            // 0x40090c
    bool enabled[8];                        // 0x400910
    u32 mask_a;                             // 0x400918
    u32 mask_b;                             // 0x40091c
};
static_assert(__builtin_offsetof(UnkSoundSystem_l10790c, mask_b) == 0x40091c, "layout");

void fn_710010790c(UnkSoundSystem_l10790c* self) {
    self->vtable = g_unk_7101a1bd38 + 0x10;
    fn_71000f68bc(reinterpret_cast<UnkSoundSystemMembers*>(self->backend));
    for (u32 i = 4; i < 8; ++i) {
        self->volumes[i] = 1.0f;
    }
    for (u32 i = 0; i < 3; ++i) {
        self->volumes[i] = 1.0f;
    }
    self->volumes[3] = 0.6f;
    for (f32& value : self->interval) {
        value = 0.0f;
    }
    self->limit_0 = 4;
    self->limits_1_2 = kUnkDefaultLimits_l10790c;
    self->limits_5_6 = {8, 4};
    self->limit_7 = 2;
    self->limits_3_4 = {0, 0};
    for (bool& flag : self->enabled) {
        flag = true;
    }
    self->mask_b = 0;
    self->mask_a = 0;
    // Each group counts as last played one interval before time zero.
    for (u32 i = 0; i < 8; ++i) {
        self->last_played[i] = 0.0f - self->interval[i];
    }
}
