// UnkTU1428 (CMorphBallMovement's unit): keeps the rolling sound in step with the ground's material,
// restarting it on the new material with the old one's settings, then sets its volume, pitch and position.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/UnkSound.h"
#include "game/CCollisionMaterialCacheComponent.h"
#include "game/UnkTU101.h"
#include "game/UnkTU1428.h"
#include "game/UnkTU2523.h"
#include "types.h"

using base::math::CVector3D;
using base::snd::SoundHandle;

struct UnkEventOwner_m_ovb0137;
struct UnkEntityWithSound;

struct UnkRollSound_l94646c {
    u8 pad_0x0[0x44];
    f32 pitch;  // 0x44
    u8 pad_0x48[0xec - 0x48];
    f32 volume;  // 0xec
    u8 pad_0xf0[0x11a - 0xf0];
    bool fading;  // 0x11a
};

// The sound manager's reference block, as this file sees it: the sound and the block's serial.
struct UnkRollSoundRef_l94646c {
    UnkRollSound_l94646c* sound;
    s64 serial;
};

// The sound `handle` names, if it is still the one the handle was made for.
static inline UnkRollSound_l94646c* Get(const SoundHandle& handle) {
    UnkRollSoundRef_l94646c* ref = reinterpret_cast<UnkRollSoundRef_l94646c*>(handle.ref);
    return ref && ref->serial == handle.serial && handle.serial != -1 ? ref->sound : nullptr;
}

// The same, with both serial tests made at once.
static inline UnkRollSound_l94646c* Resolve(const SoundHandle& handle) {
    UnkRollSoundRef_l94646c* ref = reinterpret_cast<UnkRollSoundRef_l94646c*>(handle.ref);
    if (!ref)
        return nullptr;
    const bool valid = (ref->serial == handle.serial) & (handle.serial != -1);
    return valid ? ref->sound : nullptr;
}

struct UnkRollOwner_l94646c {
    u8 pad_0x0[0x38];
    f32 transform[12];  // 0x38, 3x4 row-major: the position is the last column

    CVector3D GetPosition() const { return CVector3D{transform[3], transform[7], transform[11]}; }
};

struct UnkRollMovement_l94646c {
    u8 pad_0x0[0x30];
    UnkRollOwner_l94646c* owner;  // 0x30
    u8 pad_0x38[0xfa - 0x38];
    bool field_0xfa;
    u8 pad_0xfb[0x7e4 - 0xfb];
    bool field_0x7e4;
    u8 pad_0x7e5[0x2320 - 0x7e5];
    SoundHandle sound;  // 0x2320
    u8 pad_0x2330[0x2370 - 0x2330];
    u8 preset[0x18];  // 0x2370
    u32 material;     // 0x2388
};
static_assert(__builtin_offsetof(UnkRollMovement_l94646c, material) == 0x2388, "UnkRollMovement_l94646c layout");

static inline u32 MaterialOf(void* source) {
    return reinterpret_cast<u32 (*)(void*)>(&fn_7100798e88)(source);
}

static inline UnkInterp_7100105d34* Interp(UnkRollSound_l94646c* sound) {
    return reinterpret_cast<UnkInterp_7100105d34*>(sound);
}

static inline SoundHandle Play(UnkRollOwner_l94646c* owner, void* preset, void* params, u32 material) {
    return fn_7100d7c45c(reinterpret_cast<UnkEntityWithSound*>(owner), preset, params, material);
}

static inline bool Either(bool a, bool b) {
    return a || b;
}

static inline bool IsNear(f32 a, f32 b) {
    const f32 eps = 0.001f;
    return a - eps <= b && a + eps >= b;
}

void fn_710094646c(UnkRollMovement_l94646c* self) {
    UnkRollSound_l94646c* sound = Get(self->sound);
    void* source = fn_710094c9ac(reinterpret_cast<UnkEventOwner_m_ovb0137*>(self->owner));
    if (sound) {
        if (source) {
            u32 material = MaterialOf(source);
            if (material != self->material) {
                // The ground changed: the new material's sound goes on from where the old one was.
                f32 volume = Resolve(self->sound)->volume;
                f32 pitch = Resolve(self->sound)->pitch;
                fn_7100105a80(reinterpret_cast<UnkSound*>(Resolve(self->sound)), 0.01f, 0.0f);
                self->material = material;
                self->sound = Play(self->owner, self->preset, nullptr, material);
                if (UnkRollSound_l94646c* fresh = Get(self->sound)) {
                    fn_7100105d34(Interp(fresh), volume, false, 0.01f);
                    fn_7100105da8(Interp(Get(self->sound)), pitch, 0.01f);
                }
            }
        }
    } else if (source) {
        self->material = MaterialOf(source);
        self->sound = Play(self->owner, self->preset, nullptr, MaterialOf(source));
    } else {
        self->sound = Play(self->owner, self->preset, nullptr, 0);
    }

    UnkRollSound_l94646c* current = Get(self->sound);
    if (!current)
        return;
    if (current->fading)
        fn_7100105cf0(reinterpret_cast<UnkPlayingSound_ovb0074*>(current), self->field_0xfa ? 0.01f : 0.1f);
    bool muffled = self->field_0x7e4;
    UnkRollSound_l94646c* fading = Get(self->sound);
    const bool quick = self->field_0xfa;
    const bool audible = Either(quick, !muffled);
    fn_7100105d34(Interp(fading), audible ? 0.2f : 0.0f, false, quick ? 0.01f : 0.1f);
    if (!IsNear(Resolve(self->sound)->pitch, 0.3f))
        fn_7100105da8(Interp(Resolve(self->sound)), 0.3f, 0.3f);
    fn_7100105ebc(reinterpret_cast<UnkLoopSound_l9459b8*>(Get(self->sound)), self->owner->GetPosition());
}
