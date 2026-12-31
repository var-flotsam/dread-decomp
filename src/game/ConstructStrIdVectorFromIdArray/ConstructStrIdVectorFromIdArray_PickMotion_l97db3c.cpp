// Unit 1449 (tools/tu_map.py): picks the motion that best covers the grab's offset: for a vertical one (up or
// down) or a level one (forward or back) plays each motion of the matching list and keeps the one whose reach
// is closest to it; hands out its id, the scale to apply and whether it goes back.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/IsNear.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CAnimationComponent.h"
#include "game/UnkMotionRule.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "game/UnkTimeline.h"
#include "types.h"

#include <math.h>

using base::math::CVector3D;
using base::math::Vector3;

// A list of motion ids (0x28 bytes).
struct UnkMotionIds_l97db3c {
    base::global::CStrId* data;
    u32 count;  // 0x8
    u8 pad_0xc[0x1c];
};
static_assert(sizeof(UnkMotionIds_l97db3c) == 0x28, "list");

// The motions for a vertical offset (down, up) and for a level one (forward, back).
extern UnkMotionIds_l97db3c g_unk_717273ad58[2] __attribute__((visibility("hidden")));
extern UnkMotionIds_l97db3c g_unk_717273ada8[2] __attribute__((visibility("hidden")));

struct UnkMotionOwner_l97db3c {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x220 - 0x78];
    UnkStruct_7101176ea8* animations;  // 0x220
};

struct UnkMotionPicker_l97db3c {
    u8 pad_0x0[0x23c];
    CVector3D offset;  // 0x23c
};

struct UnkOwner_l97e088;
struct UnkHandler_l97e088;
UnkOwner_l97e088* fn_710097f1a8(UnkHandler_l97e088* self);

static inline UnkMotionOwner_l97db3c* Owner_l97db3c(UnkMotionPicker_l97db3c* self) {
    return reinterpret_cast<UnkMotionOwner_l97db3c*>(fn_710097f1a8(reinterpret_cast<UnkHandler_l97e088*>(self)));
}

// fn_71007143c8 with the set of motion parts by reference, as this function passes it.
typedef void (*UnkResetMotionFn_l97db3c)(UnkStruct_71007142e8* motion, const UnkFlags_71007142e8& parts);

// `a / b`, or 0 when `b` is about 0.
static inline f32 Ratio_l97db3c(f32 a, f32 b) {
    return IsNear(b, 0.0f) ? 0.0f : a / b;
}

bool fn_710097db3c(UnkMotionPicker_l97db3c* self, base::global::CStrId* out_id, Vector3* out_scale,
                   bool* out_back) {
    const CVector3D dir = Normalized(self->offset);

    CVector3D along;
    bool back;
    UnkMotionIds_l97db3c* list;
    f32 reach;
    f32 rise = Dot(dir, CVector3D{0.0f, 1.0f, 0.0f});
    if (IsNear(fabsf(rise), 1.0f)) {
        along = CVector3D{0.0f, 1.0f, 0.0f};
        bool upward = IsNear(rise, 1.0f);
        list = upward ? &g_unk_717273ad58[1] : &g_unk_717273ad58[0];
        reach = upward ? 0.95f : 0.85f;
        back = true;
    } else {
        if (!IsNear(fabsf(Dot(dir, CVector3D{1.0f, 0.0f, 0.0f})), 1.0f))
            return false;
        const base::math::Matrix44& m = fn_710002614c(&Owner_l97db3c(self)->transform);
        const CVector3D front = {m.m[2], m.m[6], m.m[10]};
        back = !(Dot(dir, front) >= 0.0f);
        list = back ? &g_unk_717273ada8[1] : &g_unk_717273ada8[0];
        f32 x = self->offset.x;
        along = CVector3D{(f32)((x > 0.0f) - (x < 0.0f)), 0.0f, 0.0f};
        reach = 0.9f;
    }

    UnkStruct_7101176ea8* animations = Owner_l97db3c(self)->animations;
    UnkStruct_71007142e8 motion;
    fn_71007142e8(&motion);
    const base::global::CStrId* best = nullptr;
    f32 best_error = 3.4028235e38f;
    Vector3 best_scale(0.0f, 0.0f, 0.0f);
    for (const base::global::CStrId* id = list->data; id != list->data + list->count; ++id) {
        reinterpret_cast<UnkResetMotionFn_l97db3c>(fn_71007143c8)(&motion,
                                                                  UnkFlags_71007142e8(UnkFlagsAll_71007142e8()));
        UnkTimeline* timeline =
            static_cast<UnkTimeline*>(fn_7101176d34(animations, reinterpret_cast<void*>(id->data->Key())));
        UnkMotionTracks* tracks = timeline->tracks;
        UnkFlags_71007142e8 flags = UnkFlagsAll_71007142e8();
        fn_7100b8b3bc(timeline, &motion, tracks, &flags.bits, 0.0f, timeline->frame_count);
        const CVector3D offset = self->offset;
        // Per axis: how far to go, and how far the motion goes.
        const f32 want_x = offset.x * reach;
        const f32 move_x = along.x * motion.xform.m[2][3];
        const f32 want_y = offset.y * reach;
        const f32 move_y = along.y * motion.xform.m[1][3];
        const f32 want_z = offset.z * reach;
        const f32 move_z = along.z * motion.xform.m[0][3];
        const Vector3 scale(Ratio_l97db3c(want_x, move_x), Ratio_l97db3c(want_y, move_y), Ratio_l97db3c(want_z, move_z));
        f32 error = fabsf(1.0f - (scale.x * scale.x + scale.y * scale.y + scale.z * scale.z));
        const bool better = error < best_error;
        const bool first = !best;
        if (better || first) {
            best_scale = scale;
            best = id;
            best_error = error;
        }
    }

    *out_id = *best;
    *out_scale = best_scale;
    *out_back = back;
    return true;
}
