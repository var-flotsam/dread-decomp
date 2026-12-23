// Unit 958: whether the way from a point towards the player is clear for the owner: no hit on the
// segment, no overlap of the shape at the point, and the swept shape meets a component with no one near.
// Names and layouts are placeholders.
#include <math.h>

#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharacterMovement.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkNearSelf_l63ab04;
struct UnkNearEntity_l63ab04;
bool fn_710063ab04(UnkNearSelf_l63ab04* self, const CVector3D* pos, UnkNearEntity_l63ab04* ignore);

struct UnkMatrix44_7100078c9c {
    f32 m[16];
};

// A reference to a counted object (base::RefCounted), released when the count drops to zero.
struct UnkHitRefA_ovb0198u {
    base::RefCounted* ptr;

    UnkHitRefA_ovb0198u() : ptr(nullptr) {}
    ~UnkHitRefA_ovb0198u() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};
struct UnkHitRefB_ovb0198u {
    base::RefCounted* ptr;

    UnkHitRefB_ovb0198u() : ptr(nullptr) {}
    ~UnkHitRefB_ovb0198u() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

// A vector copied component by component.
struct UnkHitVec_ovb0198u {
    f32 x, y, z;

    UnkHitVec_ovb0198u(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

// A collision hit (0x48 bytes).
struct UnkCollisionHit_ovb0198u {
    UnkHitRefA_ovb0198u object;
    UnkHitRefB_ovb0198u field_0x8;
    s32 id;
    UnkHitVec_ovb0198u point;
    UnkHitVec_ovb0198u field_0x20;
    UnkHitVec_ovb0198u normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_ovb0198u()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkCollisionHit_ovb0198u) == 0x48, "UnkCollisionHit_ovb0198u layout");

// The segment query's callback object: the closest hit so far and the segment's origin.
struct UnkSegmentHitQuery_ovb0198u {
    void** vtable;
    UnkCollisionHit_ovb0198u hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentHitQuery_ovb0198u(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkSegmentHitQuery_ovb0198u() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkHitSegment_ovb0198u {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkHitSegment_ovb0198u(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

// A point on the plane as a 3D point.
static inline CVector3D OnPlane_ovb0198u(const CVector2D& p) {
    return CVector3D{p.x, p.y, 0.0f};
}

// The player's transform: its rows, the position in their last column.
struct UnkPlayerXform_l63a7ec {
    u8 pad_0x0[0x38];
    f32 rows[3][4];  // 0x38

    base::math::Vector3 GetPosition() const { return base::math::Vector3(rows[0][3], rows[1][3], rows[2][3]); }
};

// The owner's movement: the collision mask its queries use.
struct UnkMovement_l63a7ec {
    u8 pad_0x0[0x3cc];
    u32 collision_mask;  // 0x3cc
};

struct UnkParams_l63a7ec {
    u8 pad_0x0[0x218];
    UnkMovement_l63a7ec* movement;  // 0x218
};

struct UnkOwner_l63a7ec {
    u8 pad_0x0[0x10];
    UnkParams_l63a7ec* params;  // 0x10
};

struct UnkSelf_l63a7ec {
    u8 pad_0x0[0xa0];
    UnkOwner_l63a7ec* owner;  // 0xa0
};

struct UnkShapeHolder_l63a7ec {
    u8 pad_0x0[0x158];
    UnkShape* shape;  // 0x158
};

struct UnkHitTarget_l63a7ec {
    u8 pad_0x0[0x200];
    void* field_0x200;
};

struct UnkHitComponent_l63a7ec : base::reflection::ReflectedObject {
    u8 pad_0x8[0x28];
    UnkHitTarget_l63a7ec* target;  // 0x30
};

struct UnkHitEntity_l63a7ec {
    u8 pad_0x0[0x10];
    UnkHitComponent_l63a7ec* component;  // 0x10
};

struct UnkHitObject_l63a7ec {
    u8 pad_0x0[0x10];
    UnkHitEntity_l63a7ec* entity;  // 0x10
};

static inline CVector2D Add_l63a7ec(const CVector2D& a, const CVector2D& b) {
    return CVector2D{a.x + b.x, a.y + b.y};
}
static inline CVector2D Subtract_l63a7ec(const CVector2D& a, const CVector2D& b) {
    return CVector2D{a.x - b.x, a.y - b.y};
}
static inline CVector2D Scale_l63a7ec(const CVector2D& v, f32 scale) {
    return CVector2D{v.x * scale, v.y * scale};
}

// Whether the object is a collision component whose target takes the ray.
static inline bool IsRayTarget_l63a7ec(UnkHitComponent_l63a7ec* component) {
    return fn_710009d50c(component->refl_GetDynamicClass(), fn_710085fc44()) && component->target->field_0x200;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_710063a7ec(UnkSelf_l63a7ec* self, UnkNearEntity_l63ab04* ignore, const base::math::Vector3* target) {
    UnkGameManager* gm = g_unk_7101d47310;
    UnkTree* tree = gm->field_0x608 ? static_cast<UnkTree*>(gm->field_0x608->field_0x820) : nullptr;
    if (!tree)
        return false;
    UnkPlayerXform_l63a7ec* player = reinterpret_cast<UnkPlayerXform_l63a7ec*>(fn_7100dec788(gm));
    CVector2D from;
    fn_710007b430(&from, reinterpret_cast<const CVector3D*>(target));
    CVector2D to;
    {
        const base::math::Vector3 player_pos = player->GetPosition();
        fn_710007b430(&to, reinterpret_cast<const CVector3D*>(&player_pos));
    }
    const CVector2D delta = Subtract_l63a7ec(to, from);
    const f32 dist = sqrtf(delta.x * delta.x + delta.y * delta.y);
    const CVector2D dir = {delta.x / dist, delta.y / dist};
    to = Add_l63a7ec(from, Scale_l63a7ec(dir, dist));

    const f32 margin = 0.0f;
    const CVector2D start = Subtract_l63a7ec(from, Scale_l63a7ec(dir, margin));
    const u32 mask = self->owner->params->movement->collision_mask;
    const UnkMatrix44_7100078c9c xf = BuildTranslationMatrixFromVec3(base::math::Vector3(start.x, start.y, 0.0f));
    UnkShapeHolder_l63a7ec* holder = reinterpret_cast<UnkShapeHolder_l63a7ec*>(
        fn_7100976588(reinterpret_cast<UnkFlagged*>(self->owner->params->movement)));
    {
        const UnkHitSegment_ovb0198u segment(to, start);
        if (fn_7100d5c518(tree, mask, reinterpret_cast<const UnkBox*>(&segment), nullptr, 2))
            return false;
    }
    if (QueryCollisionTreeForTransformedShapeOverlaps(tree, mask, holder->shape, reinterpret_cast<const UnkMtx44*>(&xf),
                                                      nullptr, 0))
        return false;

    u32 clear = 0;
    {
        UnkSegmentHitQuery_ovb0198u query(OnPlane_ovb0198u(from));
        UnkShape* shape = holder->shape;
        const CVector2D sweep = Scale_l63a7ec(dir, dist + margin);
        if (SweepShapeAgainstCollisionTree(tree, mask, shape, reinterpret_cast<const UnkMtx44*>(&xf),
                                           reinterpret_cast<const Vec2*>(&sweep), &query, false)) {
            UnkHitObject_l63a7ec* object = reinterpret_cast<UnkHitObject_l63a7ec*>(query.hit.object.ptr);
            UnkHitComponent_l63a7ec* component = object->entity->component;
            if (component && IsRayTarget_l63a7ec(component)) {
                const base::math::Vector3 pos = *target;
                clear = !fn_710063ab04(reinterpret_cast<UnkNearSelf_l63ab04*>(self),
                                       reinterpret_cast<const CVector3D*>(&pos), ignore);
            }
        }
    }
    return clear != 0;
}
