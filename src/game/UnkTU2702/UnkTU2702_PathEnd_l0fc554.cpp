// Unit 2702 (hint CAIComponent): an AI component's distance along x from its owner to the end of the
// path's last segment (false when the path has no segment).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkSegment2D.h"
#include "base/reflection/CClass.h"
#include "game/UnkPathOwnerAI.h"
#include "types.h"

static inline const base::math::CVector2D& Pt(const UnkPathOwnerPoint* p) {
    return *reinterpret_cast<const base::math::CVector2D*>(p);
}

bool fn_71010fc554(base::reflection::ReflectedObject* component, f32* out) {
    UnkPathOwnerAI* self = reinterpret_cast<UnkPathOwnerAI*>(component);
    u32 count = self->count;
    bool open = self->closed == 0;
    u32 flag = (count != 0) & open;
    if (count == flag)
        return false;
    u32 segments = count - flag;
    f32 x = 0.0f;
    if (segments != 0) {
        u32 last = segments - 1;
        UnkPathOwnerPoint* points = self->points;
        UnkSegment2D seg(Pt(&points[last]), Pt(flag ? &points[segments] : &points[0]));
        x = seg.end.x;
    }
    *out = __builtin_fabsf(self->owner->transform.m[3] - x);
    return true;
}
