// CSamusFloorSlideMovementState (unit 1459): after the base update (fn_71009b1e08), while sliding (states 5
// and 6) and the movement allows it (fn_71010d15ac), sweeps a box the size of the slide up from the bottom of
// the body; a hit on a surface that is not a floor and that the movement heads into ends the slide (state 6,
// blend 0). In state 6 the pose is blended by +0x1f0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CMovementComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkSegmentHit_ld5b268.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CAABoxShape2D.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkUniformScaledBoxShape2D;

void CAABoxShape2D_ScaleUniformAboutCentre(UnkUniformScaledBoxShape2D* self, f32 scale);

// The sweep's callback object: the closest hit so far and the sweep's origin.
struct UnkCeilingQuery_l99245c {
    void** vtable;
    UnkHit_ld5b268 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkCeilingQuery_l99245c(CVector3D from) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin = from;
        field_0x68 = 0;
    }
    ~UnkCeilingQuery_l99245c() { vtable = g_unk_7101a20ed8 + 2; }
};

// The swept axis-aligned box: slot 16 recomputes it after its extents change.
struct UnkCeilingBox_l99245c {
    void** vtable;
    u8 pad_0x8[0xa0];
    f32 extent_left;   // 0xa8
    f32 extent_down;   // 0xac
    f32 extent_right;  // 0xb0
    f32 extent_up;     // 0xb4
    u8 pad_0xb8[0x8];

    UnkCeilingBox_l99245c() { fn_7100d5e1b4(this); }
    ~UnkCeilingBox_l99245c() { fn_7100d5e2c8(reinterpret_cast<UnkCollisionShape*>(this)); }
    void Update() { reinterpret_cast<void (*)(UnkCeilingBox_l99245c*)>(vtable[0x80 / 8])(this); }
    void SetExtents(f32 left, f32 down, f32 right, f32 up) {
        extent_left = left;
        extent_down = down;
        extent_right = right;
        extent_up = up;
        Update();
    }
};

struct UnkCeilingOwner_l99245c {
    void** vtable;
    u8 pad_0x8[0x30];
    Transform xform;  // 0x38
};

struct UnkCeilingMovement_l99245c {
    u8 pad_0x0[0x10c];
    CVector3D direction;  // 0x10c
    u8 pad_0x118[0x2b4];
    u32 mask;  // 0x3cc
};
static_assert(__builtin_offsetof(UnkCeilingMovement_l99245c, mask) == 0x3cc, "layout");

struct UnkCeilingState_l99245c {
    u8 pad_0x0[0x30];
    UnkCeilingOwner_l99245c* owner;        // 0x30
    UnkCeilingMovement_l99245c* movement;  // 0x38
    u8 pad_0x40[0x14c];
    f32 offset;  // 0x18c
    f32 height;  // 0x190
    f32 width;   // 0x194
    s32 state;   // 0x198
    u8 pad_0x19c[0x54];
    f32 blend;  // 0x1f0
};
static_assert(__builtin_offsetof(UnkCeilingState_l99245c, blend) == 0x1f0, "layout");

struct UnkCeilingAnchor_l99245c;

void fn_71009b1e08(UnkCeilingState_l99245c* self, void* a1, void* a2, const UnkCeilingAnchor_l99245c* anchor, void* a4,
                   base::math::Matrix44* pose);

inline f32 Dot_l99245c(const UnkHitVec_ld5b268& a, const CVector3D& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

void fn_710099245c(UnkCeilingState_l99245c* self, void* a1, void* a2, const UnkCeilingAnchor_l99245c* anchor, void* a4,
                   base::math::Matrix44* pose) {
    fn_71009b1e08(self, a1, a2, anchor, a4, pose);
    if (self->state != 5 && self->state != 6)
        return;
    if (!fn_71010d15ac(reinterpret_cast<UnkGroundMovement_ovb0138*>(self->movement))) {
        Vector3 bottom = self->owner->xform.GetTranslation();
        bottom.y = self->offset + bottom.y + self->height * -0.5f;
        UnkGameManagerSub_0x608* trackers = g_unk_7101d47310->field_0x608;
        UnkTree* tree = trackers ? static_cast<UnkTree*>(trackers->field_0x820) : nullptr;
        if (tree) {
            UnkMatrix44_7100078c9c xf = BuildTranslationMatrixFromVec3(bottom);
            UnkCeilingBox_l99245c box;
            f32 width = self->width;
            box.SetExtents(width, width, width, width);
            CAABoxShape2D_ScaleUniformAboutCentre(reinterpret_cast<UnkUniformScaledBoxShape2D*>(&box), 0.999f);
            f32 distance = self->height * 0.5f + self->width;
            CVector2D sweep = {0.0f, distance};
            UnkCeilingQuery_l99245c query(reinterpret_cast<const CVector3D&>(bottom));
            if (SweepShapeAgainstCollisionTree(tree, self->movement->mask, reinterpret_cast<UnkShape*>(&box),
                                               reinterpret_cast<const UnkMtx44*>(&xf),
                                               reinterpret_cast<const Vec2*>(&sweep), &query, false) &&
                (query.hit.flags & 0x10)) {
                // A surface facing straight down is the ceiling the slide fits under.
                f32 down = Dot_l99245c(query.hit.normal, CVector3D{0.0f, -1.0f, 0.0f});
                bool ceiling = down - 0.001f <= 1.0f && down + 0.001f >= 1.0f;
                f32 into = Dot_l99245c(query.hit.normal, self->movement->direction);
                if (!ceiling && into < 0.0f) {
                    self->state = 6;
                    self->blend = 0.0f;
                }
            }
        }
    }
    if (self->state == 6) {
        pose->m[5] = self->blend * pose->m[5];
        pose->m[8] = self->blend * pose->m[8];
        const CVector2D* at = reinterpret_cast<const CVector2D*>(anchor);
        pose->m[14] = at->y + (pose->m[14] - at->y) * self->blend;
    }
}
