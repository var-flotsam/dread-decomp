// build-flags: debug-info
// Unit 45 (hint nn::time): empties a list of keyed 2D points and notifies the listeners when the last
// point (or the default one) was not at the origin. Names are placeholders.
#include "base/math/UnkScaleTolerance.h"
#include "game/UnkKeyedPointList.h"
#include "types.h"

static inline const UnkVec2& LastPoint(const UnkKeyedPointList* list) {
    if (list->count) {
        const UnkVec2* point = &list->tail->point;
        return *point;
    }
    return g_unk_710164768c;
}

static inline bool IsOutside(f32 centre, f32 value) {
    return centre - g_unk_7101647774 > value || centre + g_unk_7101647774 < value;
}

void fn_710006c434(UnkKeyedPointList* self) {
    UnkVec2 before = LastPoint(self);

    self->ClearDestroying();

    UnkVec2 now(0.0f, 0.0f);
    if (IsOutside(before.x, now.x) || IsOutside(before.y, now.y))
        base::refl_DeferredInvokePtr<UnkClone_fn_710006ca34>(&self->listeners, &now);
}
