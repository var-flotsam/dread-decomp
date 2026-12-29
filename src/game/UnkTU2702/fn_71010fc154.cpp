// Unit 2702 (hint CAIComponent): the end of an AI component's path's last segment, with the owner's
// height as third component (zero when the path has no segment).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkSegment2D.h"
#include "base/reflection/CClass.h"
#include "game/UnkPathOwnerAI.h"
#include "game/UnkXformNode.h"
#include "types.h"

static inline const base::math::CVector2D& Pt(const UnkPathOwnerPoint* p) {
    return *reinterpret_cast<const base::math::CVector2D*>(p);
}

// NON_MATCHING(functional): Conditions differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
base::math::Vector3 fn_71010fc154(base::reflection::ReflectedObject* component) {
    UnkPathOwnerAI* self = reinterpret_cast<UnkPathOwnerAI*>(component);
    u32 count = self->count;
    u8 closed = self->closed;
    u32 segments = count - ((count != 0) & (closed == 0));
    if (segments == 0)
        return base::math::Vector3(0.0f, 0.0f, 0.0f);
    UnkPathOwnerPoint* points = self->points;
    UnkSegment2D seg(Pt(points + (segments - 1)), Pt(closed == 0 && count != 0 ? points + segments : points));
    base::math::Vector3 result;
    result.z = self->owner->transform.m[11];
    result.x = seg.end.x;
    result.y = seg.end.y;
    return result;
}
