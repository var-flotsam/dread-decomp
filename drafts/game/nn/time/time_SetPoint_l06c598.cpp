// Unit 45 (hint nn::time): sets the point kept for a string id in a list of keyed 2D points, adding a node
// when the id has none, and notifies the listeners when the point is away from the last one. Placeholder names.
#include <new>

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

static inline bool IsOutside(f32 centre, f32 value) {
    return centre - g_unk_7101647774 > value || centre + g_unk_7101647774 < value;
}

// CLEANUP(steering): empty barrier: the last point's address computed apart from its load
void fn_710006c598(UnkKeyedPointList* self, const base::global::CStrId& key, const UnkVec2& point) {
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

    if (IsOutside(last.x, point.x) || IsOutside(last.y, point.y))
        base::refl_DeferredInvokePtr<UnkClone_fn_710006ca34>(&self->listeners, &point);
}
