// CDropterDiveAttack's unit (tools/tu_map.py unit 778): switches the dive to a state and plays its action. The
// dive itself (1) first steers the owner's navigation along the dive's direction and records where it started;
// its end (2) lets the AI know and steers back along the side the owner faces.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CDropterDiveAttack.h"
#include "game/UnkActor.h"
#include "game/UnkDropterDive_ovb0132.h"
#include "game/UnkTU1730.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector3D;
using base::reflection::UnkReflTypeIdArg;

struct UnkDropterAI_l4e9b20 {
    void** vtable;
};

// The kind-5 parameter block with its direction set (vtable g_unk_7101a25b10).
struct UnkDropterParams_l4e9b20 {
    void** vtable;
    CVector3D dir;  // 0x8
    bool has_dir;   // 0x14
    u32 field_0x18;
    bool field_0x1c;
    u64 field_0x20[2];
    bool field_0x30;
    u32 kind;  // 0x34
    u8 pad_0x38;
    bool field_0x39;
    u8 pad_0x3a;
    bool field_0x3b;
    u8 pad_0x3c;
    bool field_0x3d;
};
static_assert(__builtin_offsetof(UnkDropterParams_l4e9b20, field_0x3d) == 0x3d, "UnkDropterParams layout");

static inline f32 Sign(f32 v) { return (v > 0.0f) - (v < 0.0f); }

// Steers a navigation component along `dir`.
static inline void Steer(void* nav, CVector3D dir) {
    UnkDropterParams_l4e9b20 params;
    params.field_0x30 = false;
    params.field_0x20[0] = 0;
    params.field_0x20[1] = 0;
    params.vtable = g_unk_7101a25b10 + 2;
    params.field_0x39 = false;
    params.field_0x3b = false;
    params.field_0x3d = false;
    params.kind = 5;
    params.field_0x18 = 0;
    params.field_0x1c = true;
    params.dir = dir;
    params.has_dir = true;
    fn_71006f4b0c(nav, &params, 1);
}

static inline void EndDive(void* ai) {
    reinterpret_cast<void (*)(void*)>(static_cast<UnkDropterAI_l4e9b20*>(ai)->vtable[0x518 / 8])(ai);
}

// Plays `action` on the main track over all layers, through the caller's slots.
static inline void PlayAction(void* animation, u64 action, u32 flags, UnkReflTypeIdArg* mode, UnkReflTypeIdArg* mask) {
    mode->id = flags;
    mask->id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, action, 0xf4061ff25a2163d6, mode, &g_action_blend_time_default,
                                          &g_anim_time_ref_start, mask);
}

void fn_71004e9b20(UnkDropterDive_ovb0132* self, s32 state, bool only_on_change) {
    if (only_on_change && self->state == state)
        return;
    self->state = state;
    void* animation = self->owner->field_0x220;
    switch (state) {
        // Declared before the first case label: no lifetime markers, so each keeps a slot of its own.
        UnkReflTypeIdArg start_mode, start_mask, dive_mode, dive_mask, blocked_mode, blocked_mask;
        UnkReflTypeIdArg reached_mode, reached_mask, end_mode, end_mask;
    case 0:
        PlayAction(animation, 0xa4dcb5d1eacce1d8, 0, &start_mode, &start_mask);
        break;
    case 1: {
        CVector3D dir = reinterpret_cast<const CVector3D&>(self->dive_dir);
        Steer(self->owner->field_0x298, dir);
        PlayAction(animation, 0xe2fc8e7f4b5bcc27, 0, &dive_mode, &dive_mask);
        f32 x = self->owner->field_0x44;
        f32 y = self->owner->field_0x54;
        f32 z = self->owner->field_0x64;
        self->point[0] = x;
        self->point[1] = y;
        self->point[2] = z;
        break;
    }
    case 2: {
        if (self->blocked)
            PlayAction(animation, 0x57283d1470fff249, 0, &blocked_mode, &blocked_mask);
        else
            PlayAction(animation, 0x786c27607cd83bc5, 0, &reached_mode, &reached_mask);
        EndDive(self->owner->field_0x240);
        f32 side = Sign(fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38)).m[2]);
        Steer(self->owner->field_0x298, CVector3D{side, 0.0f, 0.0f});
        break;
    }
    case 3:
        PlayAction(animation, 0xe2ea001660c8ac66, 2, &end_mode, &end_mask);
        break;
    }
}
