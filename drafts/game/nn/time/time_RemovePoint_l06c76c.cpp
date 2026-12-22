// Unit 45 (hint nn::time): removes the point kept for a string id from a list of keyed 2D points and
// notifies the listeners when the last point moved because of it. Names are placeholders.
#include "base/math/UnkScaleTolerance.h"
#include "game/UnkKeyedPointList.h"
#include "types.h"

static inline const UnkVec2& LastPoint(const UnkKeyedPointList* list) {
    if (list->count)
        return list->tail->point;
    return g_unk_710164768c;
}

static inline bool IsOutside(f32 centre, f32 value, f32 tolerance) {
    return centre - tolerance > value || centre + tolerance < value;
}

void fn_710006c76c(void* member, const base::global::CStrId* id) {
    UnkKeyedPointList* self = static_cast<UnkKeyedPointList*>(member);
    UnkVec2 before = LastPoint(self);

    if (UnkKeyedPointNode* node = self->Find(*id))
        self->Remove(node);

    UnkVec2 now = LastPoint(self);
    const f32 tolerance = g_unk_7101647774;
    if (IsOutside(before.x, now.x, tolerance) || IsOutside(before.y, now.y, tolerance))
        base::refl_DeferredInvokePtr<UnkClone_fn_710006ca34>(&self->listeners, &now);
}
