// CAreaFXComponent unit: the point the effect reaches for a target: the target's point clamped into the area's
// rectangle, then the first collision hit on the segment from there to the target, or the target's own point
// when nothing is hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "game/CAreaFXComponent.h"
#include "game/UnkAreaFXResult_A5_b66.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;

struct UnkAreaFXTarget_l7fdc30 {
    u8 pad_0x0[0x14];
    f32 x;  // 0x14
    f32 y;  // 0x18
};

struct UnkHitRef_l7fdc30 {
    base::RefCounted* ptr;

    UnkHitRef_l7fdc30() : ptr(nullptr) {}
    ~UnkHitRef_l7fdc30() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkHitVec_l7fdc30 {
    f32 x, y, z;
    UnkHitVec_l7fdc30(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

// A collision hit (0x48 bytes).
struct UnkCollisionHit_l7fdc30 {
    UnkHitRef_l7fdc30 object;
    UnkHitRef_l7fdc30 field_0x8;
    s32 id;
    UnkHitVec_l7fdc30 point;
    UnkHitVec_l7fdc30 field_0x20;
    UnkHitVec_l7fdc30 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l7fdc30()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkCollisionHit_l7fdc30) == 0x48, "");

// The segment query's base callback object: the closest hit so far.
struct UnkHitQuery_l7fdc30 {
    void** vtable;
    UnkCollisionHit_l7fdc30 hit;

    UnkHitQuery_l7fdc30() : vtable(g_unk_7101a20ed8 + 2) {}
    ~UnkHitQuery_l7fdc30() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkHitSegment_l7fdc30 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkHitSegment_l7fdc30(f32 start_x, f32 start_y, f32 end_x, f32 end_y) {
        start.x = start_x;
        start.y = start_y;
        end.x = end_x;
        end.y = end_y;
        delta.x = end_x - start_x;
        delta.y = end_y - start_y;
    }
};

// `v` moved into [lo, hi].
static inline f32 Clamp(f32 v, f32 lo, f32 hi) {
    f32 r = v;
    if (v < lo)
        r = lo;
    else if (v > hi)
        r = hi;
    return r;
}

UnkAreaFXResult_A5_b66 fn_71007fdc30(UnkAreaFXRecord_A5_b66 rect, void* tree, void* object) {
    const UnkAreaFXTarget_l7fdc30* target = static_cast<const UnkAreaFXTarget_l7fdc30*>(object);
    f32 x = target->x;
    f32 y = target->y;
    f32 low_x = rect.field_0x0;
    f32 low_y = rect.field_0x4;
    f32 high_x = rect.field_0x8;
    f32 high_y = rect.field_0xc;
    f32 near_x = Clamp(x, low_x, high_x);
    f32 near_y = Clamp(y, low_y, high_y);
    UnkHitSegment_l7fdc30 segment(near_x, near_y, x, y);
    UnkHitQuery_l7fdc30 query;
    if (fn_7100d5c518(static_cast<UnkTree*>(tree), 1, reinterpret_cast<const UnkBox*>(&segment), &query, 2))
        return UnkAreaFXResult_A5_b66(query.hit.point.x, query.hit.point.y);
    return UnkAreaFXResult_A5_b66(x, y);
}
