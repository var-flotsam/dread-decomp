// UnkTU1428 (CMorphBallMovement's unit): the ball's rolling sounds for one step. Two states play a fixed
// sound of their own (started on first need); the others keep the material's rolling sound in step with the
// ground. The sound then fades in with the step and follows the owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/UnkSound.h"
#include "game/CCollisionMaterialCacheComponent.h"
#include "game/UnkTU101.h"
#include "game/UnkTU1428.h"
#include "game/UnkTU2523.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::math::CVector3D;
using base::snd::SoundHandle;

struct UnkEventOwner_m_ovb0137;
struct UnkEntityWithSound;

// The loops' sound names, built by the unit's static initialiser.
static CFilePathStrId g_unk_7172739478;
static CFilePathStrId g_unk_7172739480;
static CFilePathStrId g_unk_7172739488;

// Statics of this TU that aren't reconstructed: padding that puts the descriptors at
// their original offsets in the TU's merged globals (see layout_gap in gen_reflection.py).
namespace {
alignas(8) char unk_statics_0[0x8];
alignas(8) char unk_statics_1[0x8];
alignas(8) char unk_statics_2[0x8];
alignas(8) char unk_statics_3[0x8];
alignas(8) char unk_statics_4[0x8];
alignas(8) char unk_statics_5[0x8];
alignas(8) char unk_statics_6[0x8];
alignas(8) char unk_statics_7[0x8];
alignas(8) char unk_statics_8[0x8];
alignas(8) char unk_statics_9[0x8];
alignas(8) char unk_statics_10[0x8];
alignas(8) char unk_statics_11[0x8];
alignas(8) char unk_statics_12[0x8];
alignas(8) char unk_statics_13[0x8];
alignas(8) char unk_statics_14[0x8];
alignas(8) char unk_statics_15[0x8];
alignas(8) char unk_statics_16[0x8];
alignas(8) char unk_statics_17[0x8];
alignas(8) char unk_statics_18[0x8];
alignas(8) char unk_statics_19[0x8];
alignas(8) char unk_statics_20[0x8];
alignas(8) char unk_statics_21[0x8];
alignas(8) char unk_statics_22[0x8];
alignas(8) char unk_statics_23[0x8];
alignas(8) char unk_statics_24[0x8];
alignas(8) char unk_statics_25[0x60];
alignas(8) char unk_statics_26[0x60];
alignas(8) char unk_statics_27[0x60];
alignas(8) char unk_statics_28[0x68];
alignas(8) char unk_statics_29[0x68];
alignas(8) char unk_statics_30[0x68];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten statics between the sound names, the description's guard and the description
void refl_UnkStaticsUse_7100945d00(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = unk_statics_3;
    out[4] = unk_statics_4;
    out[5] = unk_statics_5;
    out[6] = unk_statics_6;
    out[7] = unk_statics_7;
    out[8] = unk_statics_8;
    out[9] = unk_statics_9;
    out[10] = unk_statics_10;
    out[11] = unk_statics_11;
    out[12] = unk_statics_12;
    out[13] = unk_statics_13;
    out[14] = unk_statics_14;
    out[15] = unk_statics_15;
    out[16] = unk_statics_16;
    out[17] = unk_statics_17;
    out[18] = unk_statics_18;
    out[19] = unk_statics_19;
    out[20] = unk_statics_20;
    out[21] = unk_statics_21;
    out[22] = unk_statics_22;
    out[23] = unk_statics_23;
    out[24] = unk_statics_24;
    out[25] = unk_statics_25;
    out[26] = unk_statics_26;
    out[27] = unk_statics_27;
    out[28] = unk_statics_28;
    out[29] = unk_statics_29;
    out[30] = unk_statics_30;
    out[31] = &unk_statics_anchor;
}

struct UnkRollSound_l945d00 {
    u8 pad_0x0[0x44];
    f32 pitch;  // 0x44
    u8 pad_0x48[0xec - 0x48];
    f32 volume;  // 0xec
    u8 pad_0xf0[0x11a - 0xf0];
    bool fading;  // 0x11a
};

// The sound manager's reference block, as this file sees it: the sound and the block's serial.
struct UnkRollSoundRef_l945d00 {
    UnkRollSound_l945d00* sound;
    s64 serial;
};

// The sound `handle` names, if it is still the one the handle was made for.
static inline UnkRollSound_l945d00* Get(const SoundHandle& handle) {
    UnkRollSoundRef_l945d00* ref = reinterpret_cast<UnkRollSoundRef_l945d00*>(handle.ref);
    return ref && ref->serial == handle.serial && handle.serial != -1 ? ref->sound : nullptr;
}

// The same, with both serial tests made at once.
static inline UnkRollSound_l945d00* Resolve(const SoundHandle& handle) {
    UnkRollSoundRef_l945d00* ref = reinterpret_cast<UnkRollSoundRef_l945d00*>(handle.ref);
    if (!ref)
        return nullptr;
    const bool valid = (ref->serial == handle.serial) & (handle.serial != -1);
    return valid ? ref->sound : nullptr;
}

struct UnkRollOwner_l945d00 {
    u8 pad_0x0[0x38];
    f32 transform[12];  // 0x38, 3x4 row-major: the position is the last column

    CVector3D GetPosition() const { return CVector3D{transform[3], transform[7], transform[11]}; }
};

struct UnkRollMovement_l945d00 {
    u8 pad_0x0[0x30];
    UnkRollOwner_l945d00* owner;  // 0x30
    u8 pad_0x38[0xfa - 0x38];
    bool field_0xfa;
    u8 pad_0xfb[0x7e4 - 0xfb];
    bool field_0x7e4;
    u8 pad_0x7e5[0x2288 - 0x7e5];
    s32 state;  // 0x2288
    u8 pad_0x228c[0x2320 - 0x228c];
    SoundHandle sound;  // 0x2320: the material's rolling sound
    SoundHandle field_0x2330;
    u8 pad_0x2340[0x10];
    SoundHandle field_0x2350;
    SoundHandle field_0x2360;
    u8 preset[0x18];  // 0x2370
    u32 material;     // 0x2388
    u8 pad_0x238c[0x254c - 0x238c];
    bool field_0x254c;
};
static_assert(__builtin_offsetof(UnkRollMovement_l945d00, field_0x254c) == 0x254c, "UnkRollMovement_l945d00 layout");

static inline u32 MaterialOf(void* source) {
    return reinterpret_cast<u32 (*)(void*)>(&fn_7100798e88)(source);
}

static inline UnkInterp_7100105d34* Interp(UnkRollSound_l945d00* sound) {
    return reinterpret_cast<UnkInterp_7100105d34*>(sound);
}

static inline SoundHandle Play(UnkRollOwner_l945d00* owner, void* preset, void* params, u32 material) {
    return fn_7100d7c45c(reinterpret_cast<UnkEntityWithSound*>(owner), preset, params, material);
}

static inline SoundHandle Play(UnkRollOwner_l945d00* owner, UnkSoundDesc* desc) {
    return fn_7100d7c374(reinterpret_cast<UnkEntityWithSound*>(owner), desc, &g_empty_str_id, true, true, true);
}

// `value` raised by `step`.
static inline f32 Raised(f32 value, f32 step) {
    return step + value;
}

// Held between 0 and `max`.
static inline f32 Clamp(f32 v, f32 max) {
    f32 held = 0.0f;
    if (!(v <= 0.0f))
        held = !(v >= max) ? v : max;
    return held;
}

// CLEANUP(steering): padding: the unit's unwritten statics between the sound names, the description's guard and the description
void fn_7100945d00(UnkRollMovement_l945d00* self, f32 dt) {
    static UnkSoundDesc s_desc;
    s_desc.kind.field_0x0 = 0;
    s_desc.kind.field_0x4 = 9;
    s_desc.field_0x3c = 500.0f;
    s_desc.field_0x40 = 5000.0f;
    s_desc.field_0x6c = true;
    s_desc.field_0x6d = true;

    UnkRollSound_l945d00* sound;
    bool rolling;
    switch (self->state) {
    case 4:
        if (self->field_0x254c) {
            if (!Get(self->field_0x2360)) {
                s_desc.path = g_unk_7172739478;
                s_desc.field_0x38 = 1.0f;
                s_desc.field_0x44 = 1.3f;
                self->field_0x2360 = Play(self->owner, &s_desc);
            }
            sound = Get(self->field_0x2360);
            rolling = true;
        } else {
            if (!Get(self->field_0x2350)) {
                s_desc.path = g_unk_7172739480;
                s_desc.field_0x38 = 1.0f;
                s_desc.field_0x44 = 1.0f;
                self->field_0x2350 = Play(self->owner, &s_desc);
            }
            sound = Get(self->field_0x2350);
            rolling = false;
        }
        break;
    case 2:
        if (!Get(self->field_0x2330)) {
            s_desc.path = g_unk_7172739488;
            s_desc.field_0x38 = 0.6f;
            s_desc.field_0x44 = 0.1f;
            self->field_0x2330 = Play(self->owner, &s_desc);
        }
        sound = Get(self->field_0x2330);
        rolling = true;
        break;
    default: {
        bool stopped = !Get(self->sound);
        void* source = fn_710094c9ac(reinterpret_cast<UnkEventOwner_m_ovb0137*>(self->owner));
        if (stopped) {
            if (source) {
                self->material = MaterialOf(source);
                self->sound = Play(self->owner, self->preset, nullptr, MaterialOf(source));
            } else {
                self->sound = Play(self->owner, self->preset, nullptr, 0);
            }
        } else if (source) {
            u32 material = MaterialOf(source);
            if (material != self->material) {
                // The ground changed: the new material's sound goes on from where the old one was.
                f32 volume = Resolve(self->sound)->volume;
                f32 pitch = Resolve(self->sound)->pitch;
                fn_7100105a80(reinterpret_cast<UnkSound*>(Resolve(self->sound)), 0.01f, 0.0f);
                self->material = material;
                self->sound = Play(self->owner, self->preset, nullptr, material);
                if (UnkRollSound_l945d00* fresh = Get(self->sound)) {
                    fn_7100105d34(Interp(fresh), volume, false, 0.0f);
                    fn_7100105da8(Interp(Get(self->sound)), pitch, 0.0f);
                }
            }
        }
        sound = Get(self->sound);
        rolling = true;
        break;
    }
    }
    if (!sound)
        return;

    if (sound->fading)
        fn_7100105cf0(reinterpret_cast<UnkPlayingSound_ovb0074*>(sound), self->field_0xfa ? 0.01f : 0.1f);
    f32 volume = 0.0f;
    if (!self->field_0x7e4) {
        volume = Raised(sound->volume, dt * 1.8f);
        if (volume <= 0.0f)
            volume = 0.0f;
        else
            volume = !(volume >= 0.4f) ? volume : 0.4f;
    }
    fn_7100105d34(Interp(sound), self->field_0xfa ? 0.4f : volume, false, self->field_0xfa ? 0.01f : 0.1f);
    f32 pitch = rolling ? Clamp(Raised(sound->pitch, dt * 1.8f), 1.0f) : 1.0f;
    fn_7100105da8(Interp(sound), pitch, 0.2f);
    fn_7100105ebc(reinterpret_cast<UnkLoopSound_l9459b8*>(sound), self->owner->GetPosition());
}
