// Unit 437 (CAimComponent): builds the aim frame for an angle: the aim direction (the facing side turned by
// the angle), the origin (the aim node's position from the animation, the owner's position without one), and
// the corners and ends of the aim box from the side vector, width and lengths.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::Matrix44;
using base::math::Vector3;

struct UnkAimTurn_ovb0198g;  // The callers' name for the component.

struct UnkAimFrameOwner_l347bd8 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x18c];
    UnkAnimationComponent* animation;  // 0x220
    UnkEntity* entity;                 // 0x228
};
static_assert(__builtin_offsetof(UnkAimFrameOwner_l347bd8, animation) == 0x220, "layout");

struct UnkAimFrameTunable_l347bd8 {
    u8 pad_0x0[0x5c];
    f32 length;  // 0x5c
};

struct UnkAimFrameSelf_l347bd8 {
    u8 pad_0x0[0x30];
    UnkAimFrameOwner_l347bd8* owner;  // 0x30
    u8 pad_0x38[0x278];
    UnkAimFrameTunable_l347bd8* tunable;  // 0x2b0
    u8 pad_0x2b8[0x2bc];
    f32 width;   // 0x574
    f32 length;  // 0x578
};
static_assert(__builtin_offsetof(UnkAimFrameSelf_l347bd8, tunable) == 0x2b0, "layout");
static_assert(__builtin_offsetof(UnkAimFrameSelf_l347bd8, width) == 0x574, "layout");

struct UnkAimFrame_l347bd8 {
    u8 pad_0x0[0x50];
    Vector3 origin;     // 0x50
    Vector3 left;       // 0x5c
    Vector3 right;      // 0x68
    Vector3 leftNear;   // 0x74
    Vector3 rightNear;  // 0x80
    Vector3 leftFar;    // 0x8c
    Vector3 rightFar;   // 0x98
};

inline Vector3 operator*(f32 s, const Vector3& v) {
    return Vector3(s * v.x, s * v.y, s * v.z);
}

// The matrix's last column: where it places the origin.
static inline Vector3 Translation(const Matrix44& m) {
    return Vector3(m.m[3], m.m[7], m.m[11]);
}

static inline u64 AimNodeKey() {
    return GameManagerIdTable().field_0xd58.data->Key();
}

// Poses the bone `key` of the timeline at `frame` into `out`. The shared declaration of fn_7101179e68 does not
// name its last parameter, the frame.
static inline bool PoseBone(void* anim, UnkCutsceneTimeline* timeline, u64 key, Matrix44* out, f32 frame) {
    using PoseFn = bool (*)(void*, UnkCutsceneTimeline*, u64, Matrix44*, u32, f32);
    return reinterpret_cast<PoseFn>(fn_7101179e68)(anim, timeline, key, out, 0, frame);
}

static const u64 kAimTrack = 0xf4061ff25a2163d6;

// How far the box's far end lies beyond its near end.
static inline f32 Reach(const UnkAimFrameSelf_l347bd8* self) {
    return self->tunable->length - self->length;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100347bd8(UnkAimTurn_ovb0198g* turn, f32 angle, f32* frame_out) {
    auto* self = reinterpret_cast<UnkAimFrameSelf_l347bd8*>(turn);
    auto* out = reinterpret_cast<UnkAimFrame_l347bd8*>(frame_out);
    Vector3 dir = self->owner->xform.GetAngle().y < 0.0f ? RotateVec3AboutZ(Vector3(-1.0f, 0.0f, 0.0f), -angle)
                                                         : RotateVec3AboutZ(Vector3(1.0f, 0.0f, 0.0f), angle);
    Vector3 side = Cross(Vector3(0.0f, 0.0f, -1.0f), dir);

    UnkAnimationComponent* animation = self->owner->animation;
    out->origin = self->owner->xform.GetTranslation();
    if (animation) {
        Matrix44 m = {};
        m.m[15] = 1.0f;
        m.m[10] = 1.0f;
        m.m[5] = 1.0f;
        m.m[0] = 1.0f;
        UnkTrackAction* action = fn_710070d500(CAnimationComponent_FindTrackByNameHash(animation, kAimTrack));
        if (action && fn_710009d50c(action->vf_0x18(), fn_7100c9b4f8())) {
            f32 frame = fn_7101177e24(animation, kAimTrack) * angle / 6.2831855f;
            auto* timeline = static_cast<UnkCutsceneTimeline*>(fn_7101177d2c(animation, kAimTrack));
            PoseBone(animation, timeline, AimNodeKey(), &m, frame);
            out->origin = Translation(m);
        } else if (UnkEntity* entity = self->owner->entity) {
            {
                u64 key = AimNodeKey();
                fn_71011735e8(entity, &key, &m, 0);
            }
            out->origin = Translation(m);
        }
    }

    out->left = out->origin - side * self->width;
    out->right = out->origin + side * self->width;
    out->leftNear = out->left + self->length * dir;
    out->rightNear = out->right + self->length * dir;
    out->leftFar = out->leftNear + dir * Reach(self);
    out->rightFar = out->rightNear + dir * Reach(self);
}
