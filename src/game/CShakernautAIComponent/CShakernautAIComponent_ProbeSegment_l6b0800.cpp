// CShakernautAIComponent: tests a segment from a point's plane projection along a stored 2D direction,
// 4000 units long, against the collision tree with mask 0x20.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkShakernautFacing_l6a6eac {
    f32 x;
    f32 y;
};

struct UnkShakernautAI_l6a6eac : ReflectedObject {
    u8 pad_0x8[0x14810 - 0x8];
    UnkShakernautFacing_l6a6eac facing;  // 0x14810
};

// A reference to a counted object, released when the count drops to zero.
struct UnkProbeRef_l6b0800 {
    base::RefCounted* ptr;

    UnkProbeRef_l6b0800() : ptr(nullptr) {}
    ~UnkProbeRef_l6b0800() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkProbeVec_l6b0800 {
    f32 x, y, z;

    UnkProbeVec_l6b0800(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

// A collision hit (0x48 bytes).
struct UnkProbeHit_l6b0800 {
    UnkProbeRef_l6b0800 object;
    UnkProbeRef_l6b0800 field_0x8;
    s32 id;
    UnkProbeVec_l6b0800 point;
    UnkProbeVec_l6b0800 field_0x20;
    UnkProbeVec_l6b0800 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkProbeHit_l6b0800()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkProbeHit_l6b0800) == 0x48, "hit layout");

// The segment query's callback object: the closest hit and the segment's origin.
struct UnkProbeQuery_l6b0800 {
    void** vtable;
    UnkProbeHit_l6b0800 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkProbeQuery_l6b0800(CVector3D o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin = o;
        field_0x68 = 0;
    }
    ~UnkProbeQuery_l6b0800() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkProbeSegment_l6b0800 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkProbeSegment_l6b0800(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

// A 3D point projected onto the plane.
struct UnkProbePoint2D_l6b0800 : CVector2D {
    explicit UnkProbePoint2D_l6b0800(const CVector3D& v) { fn_710007b430(this, &v); }
};

// The point a distance away from another along a direction.
inline CVector2D PointAlong_l6b0800(const CVector2D& from, CVector2D direction, f32 distance) {
    return direction * distance + from;
}

bool fn_71006b0800(UnkShakernautAI_l6a6eac* ai, Vector3 point) {
    const CVector3D* pos = reinterpret_cast<const CVector3D*>(&point);
    UnkGameManager* gm = g_unk_7101d47310;
    UnkTree* tree = gm->field_0x608 ? static_cast<UnkTree*>(gm->field_0x608->field_0x820) : nullptr;
    CVector2D from;
    UnkProbeQuery_l6b0800 query(*pos);
    fn_710007b430(&from, pos);
    UnkProbeSegment_l6b0800 segment(
        from, PointAlong_l6b0800(UnkProbePoint2D_l6b0800(*pos), CVector2D{ai->facing.x, ai->facing.y}, 4000.0f));
    return fn_7100d5c518(tree, 0x20, reinterpret_cast<const UnkBox*>(&segment), &query, 2);
}
