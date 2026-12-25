// Unit 45 (hint nn::time): sets the point kept for a string id in a list of keyed 2D points, adding a node
// when the id has none, and notifies the listeners when the point is away from the last one. Placeholder names.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/math/UnkScaleTolerance.h"
#include "game/UnkKeyedPointList.h"
#include "types.h"

struct UnkVec2_b40a3;  // two floats, as the callers name it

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
void fn_710006c598(void* list, const base::global::CStrId* id_key, const UnkVec2_b40a3* new_point) {
    UnkKeyedPointList* self = static_cast<UnkKeyedPointList*>(list);
    const base::global::CStrId& key = *id_key;
    const UnkVec2& point = *reinterpret_cast<const UnkVec2*>(new_point);
    UnkVec2 last = LastPoint(self);

    if (UnkKeyedPointNode* found = self->Find(key)) {
        found->point.x = point.x;
        found->point.y = point.y;
        found->field_0x10 = -1.0f;
    } else {
        base::global::CStrId id(key);
        UnkVec2 value(point);
        void* mem = self->allocator->Allocate(sizeof(UnkKeyedPointNode), 8, self->flags);
        if (mem) {
            UnkKeyedPointNode* node = static_cast<UnkKeyedPointNode*>(mem);
            node->key.data = id.data;
            id.data = &g_string_pool->empty;
            node->point.x = value.x;
            node->point.y = value.y;
            node->field_0x10 = -1.0f;
            node->next = nullptr;
            self->PushBack(node);
        }
    }

    if (IsOutside(last.x - g_unk_7101647774, point.x, last.x + g_unk_7101647774) ||
        IsOutside(last.y - g_unk_7101647774, point.y, last.y + g_unk_7101647774))
        base::refl_DeferredInvokePtr<UnkClone_fn_710006ca34>(&self->listeners, &point);
}
