// Unit 2702 (hint CAIComponent): an AI component's distance along x from its owner to the path's
// first point when its transform's m[2] is positive, else to its last segment's end.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkPathOwnerAI.h"
#include "game/UnkTU2702.h"
#include "types.h"

static inline const base::math::CVector2D& Pt_l0fc778(const UnkPathOwnerPoint* p) {
    return *reinterpret_cast<const base::math::CVector2D*>(p);
}

// x of the path's first point.
static inline f32 FirstX_l0fc778(const UnkPathOwnerAI* self) {
    UnkPathOwnerPoint* points = self->points;
    UnkSegment2D seg(Pt_l0fc778(points), Pt_l0fc778(self->count == 1 ? points : points + 1));
    return seg.start.x;
}

// x of the end of the path's last segment, 0 when there is none.
static inline f32 LastX_l0fc778(const UnkPathOwnerAI* self) {
    u32 n = self->count - self->Open();
    if (n == 0)
        return 0.0f;
    u32 last = n - 1;
    UnkPathOwnerPoint* points = self->points;
    UnkSegment2D seg(Pt_l0fc778(&points[last]), Pt_l0fc778(self->Open() ? &points[n] : &points[0]));
    return seg.end.x;
}

bool fn_71010fc778(void* ai, f32* out) {
    UnkPathOwnerAI* self = reinterpret_cast<UnkPathOwnerAI*>(ai);
    const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
    f32 x;
    if (m.m[2] > 0) {
        if (self->count == self->Open())
            return false;
        x = FirstX_l0fc778(self);
    } else {
        if (self->count == self->Open())
            return false;
        x = LastX_l0fc778(self);
    }
    *out = __builtin_fabsf(self->owner->transform.m[3] - x);
    return true;
}
