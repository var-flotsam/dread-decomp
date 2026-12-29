// Unit 2702 (hint CAIComponent): an AI component's x of the path's first point when its transform's
// m[2] is positive, else of its last segment's end.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkPathOwnerAI.h"
#include "game/UnkTU2702.h"
#include "types.h"

struct UnkScratchCommanderAI_l427b24;

static inline const base::math::CVector2D& Pt_l0fc478(const UnkPathOwnerPoint* p) {
    return *reinterpret_cast<const base::math::CVector2D*>(p);
}

// x of the path's first point.
static inline void FirstX_l0fc478(const UnkPathOwnerAI* self, f32* out) {
    UnkPathOwnerPoint* points = self->points;
    UnkSegment2D seg(Pt_l0fc478(points), Pt_l0fc478(self->count == 1 ? points : points + 1));
    *out = seg.start.x;
}

// x of the end of the path's last segment, 0 when there is none.
static inline void LastX_l0fc478(const UnkPathOwnerAI* self, f32* out) {
    u32 n = self->count - self->Open();
    if (n == 0) {
        *out = 0.0f;
        return;
    }
    u32 last = n - 1;
    UnkPathOwnerPoint* points = self->points;
    UnkSegment2D seg(Pt_l0fc478(&points[last]), Pt_l0fc478(self->Open() ? &points[n] : &points[0]));
    *out = seg.end.x;
}

bool fn_71010fc478(UnkScratchCommanderAI_l427b24* ai, f32* out) {
    UnkPathOwnerAI* self = reinterpret_cast<UnkPathOwnerAI*>(ai);
    const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
    if (m.m[2] > 0) {
        if (self->count == self->Open())
            return false;
        FirstX_l0fc478(self, out);
    } else {
        if (self->count == self->Open())
            return false;
        f32 x;
        LastX_l0fc478(self, &x);
        *out = x;
    }
    return true;
}
