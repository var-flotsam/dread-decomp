// CAutsharpAIComponent unit (tools/tu_map.py unit 572): whether the way ahead is blocked: sweeps a segment
// along the facing direction (turned along a steep floor) through the collision tree, else asks the fallback
// check. Names and layouts are placeholders.
#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkAutsharpAI_l3cb720;
bool fn_71003cb720(UnkAutsharpAI_l3cb720* self);

// The owner's movement: the floor segment it stands on at +0x9a0.
struct UnkMovement_l3cb4f8 {
    u8 pad_0x0[0x9a0];
    UnkSegment2D floor;  // 0x9a0
};

struct UnkAutsharpOwner_l3cb4f8 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x218 - 0x68];
    UnkMovement_l3cb4f8* movement;  // 0x218
    u8 pad_0x220[0x37c - 0x220];
    f32 radius;  // 0x37c
};
static_assert(__builtin_offsetof(UnkAutsharpOwner_l3cb4f8, radius) == 0x37c, "owner layout");

struct UnkAutsharpAI_l3cb4f8 {
    u8 pad_0x0[0x30];
    UnkAutsharpOwner_l3cb4f8* owner;  // 0x30
    u8 pad_0x38[0x14760 - 0x38];
    CVector2D facing;  // 0x14760
};
static_assert(__builtin_offsetof(UnkAutsharpAI_l3cb4f8, facing) == 0x14760, "layout");

// ---- the collision-tree segment query ----

struct UnkHitRef_l3cb4f8 {
    base::RefCounted* ptr;

    UnkHitRef_l3cb4f8() : ptr(nullptr) {}
    ~UnkHitRef_l3cb4f8() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkHitVec_l3cb4f8 {
    f32 x, y, z;
    UnkHitVec_l3cb4f8(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkCollisionHit_l3cb4f8 {
    UnkHitRef_l3cb4f8 object;
    UnkHitRef_l3cb4f8 field_0x8;
    s32 id;
    UnkHitVec_l3cb4f8 point;
    UnkHitVec_l3cb4f8 field_0x20;
    UnkHitVec_l3cb4f8 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l3cb4f8()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};

struct UnkSegmentHitQuery_l3cb4f8 {
    void** vtable;
    UnkCollisionHit_l3cb4f8 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentHitQuery_l3cb4f8(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin = o;
        field_0x68 = 0;
    }
    ~UnkSegmentHitQuery_l3cb4f8() { vtable = g_unk_7101a20ed8 + 2; }
};

// A swept segment: its two ends and the vector between them.
struct UnkHitSegment_l3cb4f8 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    // From a start point and the step to the end.
    UnkHitSegment_l3cb4f8(const CVector2D& s, const CVector2D& d)
        : start(s), end{d.x + start.x, d.y + start.y}, delta{end.x - start.x, end.y - start.y} {}
    UnkHitSegment_l3cb4f8& operator=(const UnkHitSegment_l3cb4f8& other) asm("fn_71001259f4");
};

struct UnkTree;
struct UnkBox;

inline CVector2D Position2D(const UnkAutsharpOwner_l3cb4f8* owner) {
    return CVector2D{owner->x, owner->y};
}

bool fn_71003cb4f8(UnkAutsharpAI_l3cb4f8* self) {
    const UnkAutsharpOwner_l3cb4f8* owner = self->owner;
    f32 reach = owner->radius + 10.0f;
    UnkHitSegment_l3cb4f8 segment(Position2D(owner), CVector2D{self->facing.x * reach, reach * self->facing.y});

    UnkMovement_l3cb4f8* movement = owner->movement;
    if (fn_71010cc3a4(movement) == 1) {
        UnkSegment2D* floor = &movement->floor;
        if (fn_7100125e78(floor).y >= 0.7f && fn_7100125e78(floor).y < 1.0f) {
            UnkVec2Result n = fn_7100125e78(floor);
            const UnkAutsharpOwner_l3cb4f8* body = self->owner;
            f32 down_reach = body->radius + 50.0f;
            segment = UnkHitSegment_l3cb4f8(Position2D(body), CVector2D{-n.x * down_reach, n.y * down_reach});
        }
    }

    const UnkAutsharpOwner_l3cb4f8* at = self->owner;
    UnkSegmentHitQuery_l3cb4f8 query(CVector3D{at->x, at->y, at->z});
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    if (fn_7100d5c518(tree, 0x80409, reinterpret_cast<const UnkBox*>(&segment), &query, 2))
        return true;
    return fn_71003cb720(reinterpret_cast<UnkAutsharpAI_l3cb720*>(self));
}
