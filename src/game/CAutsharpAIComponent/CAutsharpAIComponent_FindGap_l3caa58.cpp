// CAutsharpAIComponent unit (572): whether the Autsharp has come to a gap it can drop through: no floor under it
// or a step ahead, but walls ahead of and behind the point below it, 100 or 200 units apart. Keeps the gap's width
// and where to go.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "game/UnkAutsharpAI_b0117.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// A reference to a counted object, released when the count drops to zero.
struct UnkHitRef_l3caa58 {
    base::RefCounted* ptr;

    UnkHitRef_l3caa58() : ptr(nullptr) {}
    ~UnkHitRef_l3caa58() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkHitVec_l3caa58 {
    f32 x, y, z;

    UnkHitVec_l3caa58(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

// A collision hit (0x48 bytes).
struct UnkHit_l3caa58 {
    UnkHitRef_l3caa58 object;
    UnkHitRef_l3caa58 field_0x8;
    s32 id;
    UnkHitVec_l3caa58 point;
    UnkHitVec_l3caa58 field_0x20;
    UnkHitVec_l3caa58 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkHit_l3caa58()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkHit_l3caa58) == 0x48, "UnkHit_l3caa58 layout");

// The segment query's callback object: the closest hit and the segment's origin.
struct UnkSegmentQuery_l3caa58 {
    void** vtable;
    UnkHit_l3caa58 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentQuery_l3caa58(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkSegmentQuery_l3caa58() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkSegment_l3caa58 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkSegment_l3caa58(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

static inline CVector3D Position(UnkAutsharpOwner_b0117* owner) {
    return CVector3D{owner->xform.m[0][3], owner->xform.m[1][3], owner->xform.m[2][3]};
}

static inline bool Hits(UnkTree* tree, const UnkSegment_l3caa58& segment, UnkSegmentQuery_l3caa58& query) {
    return fn_7100d5c518(tree, 0x80409, reinterpret_cast<const UnkBox*>(&segment), &query, 2);
}

static inline bool IsNear(f32 a, f32 b, f32 tolerance) {
    return a - tolerance <= b && a + tolerance >= b;
}

bool fn_71003caa58(UnkAutsharpAI_b0117* self) {
    const CVector3D& facing = reinterpret_cast<const CVector3D&>(self->field_0x14760);
    const f32 radius = self->owner->radius;
    base::math::Vector3 pos = self->owner->xform.GetTranslation();
    const base::math::Matrix44& m = self->owner->xform.GetMatrix();
    const CVector2D at{pos.x, pos.y};
    UnkSegment_l3caa58 down(at, at - CVector2D{m.m[1], m.m[5]} * (radius * 1.1f));
    UnkSegmentQuery_l3caa58 below(Position(self->owner));
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    bool floor = Hits(tree, down, below);
    if (floor) {
        const CVector3D step = Position(self->owner) + facing * 50.0f;
        pos = base::math::Vector3(step.x, step.y, step.z);
        const base::math::Matrix44& m = self->owner->xform.GetMatrix();
        const CVector2D at{pos.x, pos.y};
        UnkSegment_l3caa58 step_down(at, at - CVector2D{m.m[1], m.m[5]} * (radius * 1.1f));
        UnkSegmentQuery_l3caa58 step_below(CVector3D{pos.x, pos.y, pos.z});
        floor = Hits(tree, step_down, step_below);
    }
    if (!floor) {
        const base::math::Matrix44& m = self->owner->xform.GetMatrix();
        const CVector2D foot = CVector2D{pos.x, pos.y} - CVector2D{m.m[1], m.m[5]} * (radius * 1.1f);
        const CVector2D side{facing.x * 200.0f, facing.y * 200.0f};
        UnkSegment_l3caa58 ahead(foot, foot + side);
        UnkSegment_l3caa58 behind(foot, foot - side);
        UnkSegmentQuery_l3caa58 ahead_query(Position(self->owner));
        UnkSegmentQuery_l3caa58 behind_query(Position(self->owner));
        const bool found_ahead = Hits(tree, ahead, ahead_query);
        const bool found_behind = Hits(tree, behind, behind_query);
        if (found_ahead && found_behind) {
            const CVector3D a{ahead_query.hit.point.x, ahead_query.hit.point.y, ahead_query.hit.point.z};
            const CVector3D b{behind_query.hit.point.x, behind_query.hit.point.y, behind_query.hit.point.z};
            const CVector3D now = Position(self->owner);
            const base::math::Matrix44& m = self->owner->xform.GetMatrix();
            const f32 bottom_sq = DistanceSq(now - CVector3D{m.m[1], m.m[5], m.m[9]} * (radius * 1.1f), a);
            const f32 half = radius * 0.5f;
            if (bottom_sq < half * half)
                return false;
            const f32 apart_sq = DistanceSq(a, b);
            u32 kind = 0;
            if (IsNear(apart_sq, 200.0f * 200.0f, 1.0f))
                kind = 2;
            else if (IsNear(apart_sq, 100.0f * 100.0f, 1.0f))
                kind = 1;
            if (kind != 0) {
                self->field_0x1477c = kind;
                const UnkHitVec_l3caa58& hit = ahead_query.hit.point;
                const CVector3D target = CVector3D{hit.x, hit.y, hit.z} - facing * 50.0f;
                CVector2D way;
                {
                    const CVector3D to = target - Position(self->owner);
                    fn_710007b430(&way, &to);
                }
                Normalize(way);
                self->field_0x1476c.x = way.x;
                self->field_0x1476c.y = way.y;
                CVector2D goal;
                fn_710007b430(&goal, &target);
                self->field_0x14774.x = goal.x;
                self->field_0x14774.y = goal.y;
                self->field_0x14780 = true;
                return true;
            }
        }
    }
    return false;
}
