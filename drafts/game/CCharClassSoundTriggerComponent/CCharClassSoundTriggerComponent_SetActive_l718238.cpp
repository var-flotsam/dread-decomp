// CCharClassSoundTriggerComponent's unit: switches the trigger's sound effects on or off through the
// sound manager (a reverb send and a group duck), only when the state changes.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/snd/CSoundSystem.h"
#include "game/UnkTU23.h"
#include "types.h"

struct UnkSoundHandle_b46a1;

void fn_7100108b90(char* self, u32 id, const UnkSoundHandle_b46a1& handle, f32 value);
void fn_7100108be8(UnkSoundMgr* self, const u32* mask, f32 time);

struct UnkSoundTrigger_l718238 {
    u8 pad_0x0[0xac0];
    u32 reverb_0xac0;
    u32 duck_0xac4;
    bool active_0xac8;
};
static_assert(__builtin_offsetof(UnkSoundTrigger_l718238, active_0xac8) == 0xac8, "layout");

static inline u32 SoundBit(u32 bit) {
    return 1u << bit;
}

void fn_7100718238(UnkSoundTrigger_l718238* self, bool active) {
    if (self->active_0xac8 == active)
        return;

    static const u32 kDuckMask = SoundBit(0) | SoundBit(5) | SoundBit(6);
    UnkSoundMgr*& sound = g_unk_7101d4d820;
    alignas(8) u32 reverb_on_mask;
    alignas(8) u32 duck_on_mask;
    alignas(8) u32 reverb_off_mask;
    alignas(8) u32 duck_off_mask;
    if (active) {
        if (u32 reverb = self->reverb_0xac0) {
            UnkSoundMgr* mgr = sound;
            reverb_on_mask = 1;
            fn_7100108b90(reinterpret_cast<char*>(mgr), reverb,
                          *reinterpret_cast<const UnkSoundHandle_b46a1*>(&reverb_on_mask), 0.2f);
        }
        if (u32 duck = self->duck_0xac4) {
            UnkSoundMgr* mgr = sound;
            duck_on_mask = kDuckMask;
            fn_7100108c2c(mgr, &duck_on_mask, duck, 0.2f);
        }
    } else {
        if (self->reverb_0xac0) {
            reverb_off_mask = 1;
            fn_7100108be8(sound, &reverb_off_mask, 0.2f);
        }
        if (self->duck_0xac4) {
            duck_off_mask = kDuckMask;
            fn_7100108c2c(sound, &duck_off_mask, 0, 0.2f);
        }
    }
    self->active_0xac8 = active;
}
