// CShakernautAIComponent unit: takes one of two ranges from the enemy movement's parameters (when its
// mode is 1) and marks it taken, then fades the playing sound or starts a new one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/SoundHandle.h"
#include "game/CEnemyMovement.h"
#include "game/UnkTU101.h"
#include "game/UnkTU2523.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::reflection::ReflectedObject;

struct UnkInterp_7100105d34;

// The path the sound is started with, built by the unit's static initialiser.
static CFilePathStrId g_unk_7172706498;

// Statics of this TU that aren't reconstructed: padding that puts the descriptors at
// their original offsets in the TU's merged globals (see layout_gap in gen_reflection.py).
namespace {
alignas(8) char unk_statics_0[0x8];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the 8 bytes of unit statics between the sound path and the description's guard
void refl_UnkStaticsUse_71006b1228(void** out) {
    out[0] = unk_statics_0;
    out[1] = &unk_statics_anchor;
}

struct UnkRange_l6b1228 {
    f32 min;
    f32 max;

    UnkRange_l6b1228& operator=(const UnkRange_l6b1228& other) {
        min = other.min;
        max = other.max;
        return *this;
    }
};

struct UnkMovementParams_l6b1228 {
    u8 pad_0x0[0x8c];
    UnkRange_l6b1228 range;  // 0x8c
};

struct UnkMovement_l6b1228 {
    void** vtable;
    u8 pad_0x8[0x8e0];
    UnkMovementParams_l6b1228 params;  // 0x8e8

    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkMovement_l6b1228*)>(vtable[0])(this);
    }
};

struct UnkActor_l6b1228 {
    u8 pad_0x0[0x1f0];
    UnkMovement_l6b1228* movement;  // 0x1f0
};

// The handle's view of the reference block.
struct UnkSoundRefView_l6b1228 {
    u8* sound;
    s64 serial;
};

static inline u8* Playing(const base::snd::SoundHandle& handle) {
    const UnkSoundRefView_l6b1228* ref = reinterpret_cast<const UnkSoundRefView_l6b1228*>(handle.ref);
    if (ref && ref->serial == handle.serial && handle.serial != -1)
        return ref->sound;
    return nullptr;
}

struct UnkPlayingSound_l6b1228 {
    u8 pad_0x0[0x118];
    bool field_0x118;  // 0x118
};

struct UnkShakernautSound_l6b1228 {
    bool taken_first;   // 0x14868
    bool taken_second;  // 0x14869
    u8 pad_0x2[0x12];
    UnkRange_l6b1228 first;   // 0x1487c
    UnkRange_l6b1228 second;  // 0x14884
    u8 pad_0x24[4];
    base::snd::SoundHandle handle;  // 0x14890
};

struct UnkShakernautAI_l6b1228 {
    u8 pad_0x0[0x30];
    UnkActor_l6b1228* actor;  // 0x30
    u8 pad_0x38[0x14868 - 0x38];
    UnkShakernautSound_l6b1228 sound;  // 0x14868
};
static_assert(__builtin_offsetof(UnkShakernautAI_l6b1228, sound) == 0x14868, "layout");

// CLEANUP(steering): padding: the 8 bytes of unit statics between the sound path and the description's guard
void fn_71006b1228(ReflectedObject* ai, bool first) {
    UnkShakernautAI_l6b1228* self = reinterpret_cast<UnkShakernautAI_l6b1228*>(ai);
    UnkShakernautSound_l6b1228* sound = &self->sound;
    UnkMovement_l6b1228* movement = self->actor->movement;
    movement = movement && fn_710009d50c(movement->vf_0x0(), fn_71010c74e0()) ? movement : nullptr;
    UnkMovementParams_l6b1228* params = fn_71010cc3a4(movement) == 1 ? &movement->params : nullptr;
    if (first) {
        sound->first = params->range;
        sound->taken_first = true;
    } else {
        sound->second = params->range;
        sound->taken_second = true;
    }
    if (u8* playing = Playing(sound->handle)) {
        if (!reinterpret_cast<UnkPlayingSound_l6b1228*>(playing)->field_0x118)
            fn_71001059f0(reinterpret_cast<UnkInterp_7100105d34*>(playing), 0.2f);
        return;
    }
    static UnkSoundDesc s_description;
    s_description.kind.field_0x0 = 0;
    s_description.path = g_unk_7172706498;
    s_description.field_0x38 = 1.0f;
    s_description.field_0x4c = 0.0f;
    s_description.field_0x6c = true;
    s_description.field_0x6d = true;
    sound->handle = fn_7100d7c374(reinterpret_cast<UnkEntityWithSound*>(self->actor), &s_description,
                                  &base::global::CStrId::Empty(), false, true, true);
}
