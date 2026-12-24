// CCharClassSoundTriggerComponent's unit: stores the flag and, when it changed, makes two calls to the sound
// manager for it. Names and layouts are placeholders.
#include "base/snd/CSoundSystem.h"
#include "game/UnkFlags_7101176ea8.h"
#include "game/UnkSoundHandle_b46a1.h"
#include "game/UnkTU23.h"
#include "types.h"

void fn_7100108b90(char* self, u32 id, const UnkSoundHandle_b46a1& handle, f32 value);
void fn_7100108be8(UnkSoundMgr* self, const u32* mask, f32 time);

// Statics of this TU that aren't reconstructed: padding that puts the mask and its guard at their original
// offsets in the TU's merged globals.
namespace {
alignas(8) char unk_statics_0[0x8];
alignas(8) char unk_statics_1[0x8];
alignas(8) char unk_statics_2[0x8];
alignas(8) char unk_statics_3[0x8];
char unk_statics_anchor;
}
// CLEANUP(steering): padding: the unit's unwritten 0x20 bytes of statics between the mask and its guard
void refl_UnkStaticsUse_7100718238(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = unk_statics_3;
    out[4] = &unk_statics_anchor;
}

struct UnkSoundTrigger_l718238 {
    u8 pad_0x0[0xac0];
    u32 field_0xac0;
    u32 field_0xac4;
    bool field_0xac8;
};
static_assert(__builtin_offsetof(UnkSoundTrigger_l718238, field_0xac8) == 0xac8, "layout");

static inline u32 Bit(u32 bit) {
    return 1u << bit;
}

static inline void CallOn_0x108b90(UnkSoundMgr* sound, u32 id, UnkFlags_7101176ea8 bits, f32 value) {
    fn_7100108b90(reinterpret_cast<char*>(sound), id, reinterpret_cast<const UnkSoundHandle_b46a1&>(bits), value);
}

static inline void CallOn_0x108be8(UnkSoundMgr* sound, UnkFlags_7101176ea8 bits, f32 value) {
    fn_7100108be8(sound, &bits.value, value);
}

static inline void CallOn_0x108c2c(UnkSoundMgr* sound, UnkFlags_7101176ea8 bits, u32 x2, f32 value) {
    fn_7100108c2c(sound, &bits.value, x2, value);
}

// CLEANUP(steering): padding: the unit's unwritten 0x20 bytes of statics between the mask and its guard
void fn_7100718238(UnkSoundTrigger_l718238* self, bool flag) {
    if (self->field_0xac8 == flag)
        return;

    static const u32 kMask = Bit(0) | Bit(5) | Bit(6);
    if (flag) {
        if (self->field_0xac0)
            CallOn_0x108b90(g_unk_7101d4d820, self->field_0xac0, 1, 0.2f);
        if (self->field_0xac4)
            CallOn_0x108c2c(g_unk_7101d4d820, kMask, self->field_0xac4, 0.2f);
    } else {
        if (self->field_0xac0)
            CallOn_0x108be8(g_unk_7101d4d820, 1, 0.2f);
        if (self->field_0xac4)
            CallOn_0x108c2c(g_unk_7101d4d820, kMask, 0, 0.2f);
    }
    self->field_0xac8 = flag;
}
