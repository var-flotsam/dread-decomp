// Unit 1428 (CMorphBallMovement hint): updates the rolling sound of the mode in use: on the first call
// with no sound playing, stops and forgets all four mode sounds; while the sound plays, fades its
// volume and pitch down over time (or sets them back) and moves it to the owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkTU101.h"
#include "game/UnkTU1428.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "types.h"

using base::math::CVector3D;

// The playing sound as this unit sees it (its fades are the interpolators fn_7100105d34 and
// fn_7100105da8 drive).
struct UnkRollSound_93fab8 {
    u8 pad_0x0[0x8];
    f32 level;  // 0x8
    u8 pad_0xc[0x38];
    f32 pitch;  // 0x44
    u8 pad_0x48[0xa4];
    f32 volume;  // 0xec
};


inline UnkRollSound_93fab8* SoundOf_93fab8(const base::snd::SoundHandle& handle) {
    if (handle.ref && handle.ref->serial == handle.serial && handle.serial != -1)
        return reinterpret_cast<UnkRollSound_93fab8*>(handle.ref->object);
    return nullptr;
}

// The owner's sound component (fn_7100d7c558 stops a handle's sound through it) and its position.
struct UnkRollSoundOwner_93fab8 {
    u8 pad_0x0[0x38];
    f32 transform[12];  // 0x38, 3x4 row-major: the position is the last column
    u8 pad_0x68[0x250];
    void* sounds;  // 0x2b8

    CVector3D GetPosition() const { return CVector3D{transform[3], transform[7], transform[11]}; }
};

struct UnkMorphBallMovement_93fab8 {
    u8 pad_0x0[0x30];
    UnkRollSoundOwner_93fab8* owner;  // 0x30
    u8 pad_0x38[0x2250];
    u32 mode;  // 0x2288
    u8 pad_0x228c[0x94];
    base::snd::SoundHandle sound_default;  // 0x2320
    base::snd::SoundHandle sound_mode2;    // 0x2330
    u8 pad_0x2340[0x10];
    base::snd::SoundHandle sound_mode4;      // 0x2350
    base::snd::SoundHandle sound_mode4_alt;  // 0x2360
    u8 pad_0x2370[0x1dc];
    bool use_alt;  // 0x254c
};
static_assert(__builtin_offsetof(UnkMorphBallMovement_93fab8, use_alt) == 0x254c, "use_alt");

// Stops the handle's sound with a fade (the definition is generated: src/lifted/).
struct UnkBallActor_l9459b8;
void fn_7100d7c558(UnkBallActor_l9459b8* actor, base::snd::SoundHandle* handle, f32 fade, f32 delay);

static inline void StopSound(UnkRollSoundOwner_93fab8* owner, base::snd::SoundHandle* handle, f32 fade) {
    fn_7100d7c558(reinterpret_cast<UnkBallActor_l9459b8*>(owner), handle, fade, 0.0f);
}

void fn_710093fab8(UnkMorphBall_l93f98c* ball, f32 dt, bool rolling) {
    auto* self = reinterpret_cast<UnkMorphBallMovement_93fab8*>(ball);
    base::snd::SoundHandle handle = g_unk_7108b6c460;
    switch (self->mode) {
    case 4:
        handle = !self->use_alt ? self->sound_mode4 : self->sound_mode4_alt;
        break;
    case 2:
        handle = self->sound_mode2;
        break;
    default:
        handle = self->sound_default;
        break;
    }

    if (self->owner->sounds && (!rolling || !SoundOf_93fab8(handle))) {
        StopSound(self->owner, &self->sound_mode4_alt, 0.0f);
        StopSound(self->owner, &self->sound_mode4, 0.0f);
        StopSound(self->owner, &self->sound_mode2, 0.0f);
        StopSound(self->owner, &self->sound_default, 0.0f);
        self->sound_default = g_unk_7108b6c460;
        self->sound_mode2 = g_unk_7108b6c460;
        self->sound_mode4 = g_unk_7108b6c460;
        self->sound_mode4_alt = g_unk_7108b6c460;
    }

    UnkRollSound_93fab8* sound = SoundOf_93fab8(handle);
    if (!sound || !(sound->level > 0.0f))
        return;

    f32 volume;
    f32 pitch;
    if (rolling) {
        volume = sound->volume + dt * -8.0f;
        volume = !(volume <= 0.0f) ? (!(volume >= 0.4f) ? volume : 0.4f) : 0.0f;
        fn_7100105d34(reinterpret_cast<UnkInterp_7100105d34*>(sound), volume, false, 0.2f);
        pitch = SoundOf_93fab8(handle)->pitch + dt * -12.0f;
        if (pitch <= 0.3f)
            pitch = 0.3f;
        else
            pitch = !(pitch >= 1.1f) ? pitch : 1.1f;
    } else {
        volume = 0.0f;
        fn_7100105d34(reinterpret_cast<UnkInterp_7100105d34*>(sound), volume, false, 0.2f);
        pitch = 0.4f;
    }
    fn_7100105da8(reinterpret_cast<UnkInterp_7100105d34*>(SoundOf_93fab8(handle)), pitch, 0.2f);

    fn_7100105ebc(reinterpret_cast<UnkLoopSound_l9459b8*>(SoundOf_93fab8(handle)), self->owner->GetPosition());
    if (volume <= 0.0f)
        StopSound(self->owner, &handle, 0.2f);
}
