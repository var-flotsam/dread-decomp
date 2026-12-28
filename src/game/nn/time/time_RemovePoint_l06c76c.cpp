// Unit 45 (hint nn::time): removes the point kept for a string id from a list of keyed 2D points and
// notifies the listeners when the last point moved because of it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkScaleTolerance.h"
#include "game/UnkKeyedPointList.h"
#include "types.h"

// CLEANUP(steering): empty barrier: the last point's address computed apart from its load
static inline const UnkVec2& LastPoint(const UnkKeyedPointList* list) {
    if (list->count) {
        const UnkVec2* point = &list->tail->point;
        // Keeps the address an instruction of its own; a build with debug information does it without this.
        asm("" : "+r"(point));
        return *point;
    }
    return g_unk_710164768c;
}

// Whether `value` is outside of the range.
static inline bool IsOutside(f32 low, f32 value, f32 high) {
    return low > value || high < value;
}

// CLEANUP(steering): empty barrier: the last point's address computed apart from its load
void fn_710006c76c(void* list, const base::global::CStrId* id) {
    UnkKeyedPointList* self = static_cast<UnkKeyedPointList*>(list);
    UnkVec2 before = LastPoint(self);

    if (UnkKeyedPointNode* node = self->Find(*id))
        self->Remove(node);

    UnkVec2 now = LastPoint(self);
    if (IsOutside(before.x - g_unk_7101647774, now.x, before.x + g_unk_7101647774) ||
        IsOutside(before.y - g_unk_7101647774, now.y, before.y + g_unk_7101647774))
        base::refl_DeferredInvokePtr<UnkClone_fn_710006ca34>(&self->listeners, &now);
}
