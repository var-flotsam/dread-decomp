// Unit 2702 (hint CAIComponent): the first point of an AI component's path, with the owner's
// height as third component (zero when the path has no segment).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/CClass.h"
#include "game/UnkPathOwnerAI.h"
#include "game/UnkXformNode.h"
#include "types.h"

static inline const base::math::CVector2D& Pt(const UnkPathOwnerPoint* p) {
    return *reinterpret_cast<const base::math::CVector2D*>(p);
}

base::math::Vector3 fn_71010fc1f4(base::reflection::ReflectedObject* component) {
    UnkPathOwnerAI* self = reinterpret_cast<UnkPathOwnerAI*>(component);
    u32 count = self->count;
    bool open = self->closed == 0;
    if (count == ((count != 0) & open))
        return base::math::Vector3(0.0f, 0.0f, 0.0f);
    UnkPathOwnerPoint* points = self->points;
    UnkSegment2D seg(Pt(points), Pt(count == 1 ? points : points + 1));
    base::math::Vector3 result;
    result.z = self->owner->transform.m[11];
    result.x = seg.start.x;
    result.y = seg.start.y;
    return result;
}
