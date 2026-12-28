// Unit 560 (CAutectorAIComponent): while the owner plays the "fly" track, flashes its model slots between black
// and white with a sine of the track's time.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU127.h"
#include "types.h"

using base::global::CStrId;

struct UnkAutectorSlots_l3bb534 {
    u8 pad_0x0[0x50];
    UnkStruct_71001436f4* slots;  // 0x50
};

struct UnkAutectorOwner_l3bb534 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    UnkAutectorSlots_l3bb534* model;   // 0x228
};

struct UnkAutector_l3bb534 {
    u8 pad_0x0[0x30];
    UnkAutectorOwner_l3bb534* owner;  // 0x30
};

struct UnkAutectorTrackKey_l3bb534 {
    u8 pad_0x0[0x30];
    u64 key;  // 0x30
};

static inline void SetModelColour(UnkAutectorSlots_l3bb534* model, const base::math::CVector4D& colour) {
    fn_71001436f4(model->slots, 0, &colour, 1);
}

// Black below zero, white from it on.
static inline void Flash(UnkAutectorSlots_l3bb534* model, f32 wave) {
    const f32 shade = wave < 0.0f ? 0.0f : 1.0f;
    SetModelColour(model, base::math::UnkVector4D(shade, shade, shade, 1.0f));
}

static inline u64 TrackKind_l3bb534() {
    return reinterpret_cast<const UnkAutectorTrackKey_l3bb534*>(GameManagerIdTable().field_0x10c0.data)->key;
}

void fn_71003bb534(UnkAutector_l3bb534* self) {
    UnkAnimationComponent* animation = self->owner->animation;
    static CStrId s_fly("fly", true);
    if (animation && fn_7101177ae8(animation, TrackKind_l3bb534())->data == s_fly.data) {
        f32 time = fn_7101177f58(animation, TrackKind_l3bb534());
        UnkAutectorSlots_l3bb534* model = self->owner->model;
        if (model && model->slots) {
            f32 slow = sinf(powf(time, 2.5f) * 0.0031415929552167654f);
            f32 fast = sinf(time * 0.628318548f);
            f32 wave = time < 20.0f ? fast : slow;
            Flash(model, wave);
        }
    }
}
