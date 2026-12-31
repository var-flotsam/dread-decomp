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

static inline bool HasPoints(const UnkPathOwnerAI& ai) {
    return ai.count != 0;
}

static inline bool IsClosed(const UnkPathOwnerAI& ai) {
    return ai.closed != 0;
}

base::math::Vector3 fn_71010fc154(base::reflection::ReflectedObject* component) {
    UnkPathOwnerAI* self = reinterpret_cast<UnkPathOwnerAI*>(component);
    const u32 segments = self->count - self->Open();
    if (segments == 0)
        return base::math::Vector3(0.0f, 0.0f, 0.0f);
    const u32 last = segments - 1;
    const bool open = HasPoints(*self) && !IsClosed(*self);
    const UnkPathOwnerPoint* points = self->points;
    UnkSegment2D seg(Pt(&points[last]), open ? Pt(&points[segments]) : Pt(points));
    base::math::Vector3 result;
    result.z = self->owner->transform.m[11];
    result.x = seg.end.x;
    result.y = seg.end.y;
    return result;
}
