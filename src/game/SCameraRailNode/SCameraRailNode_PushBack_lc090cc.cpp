// SCameraRailNode's unit (tools/tu_map.py): appends a copy of a camera-rail node (0x58 bytes: vtable, three
// words, a callback set) to an array of them, growing it first when it is full (each node moved over).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/SCameraRailNode.h"
#include "game/UnkCopiedRailNode.h"
#include "types.h"

void fn_7100c090cc(base::global::CRntVector<UnkRailNode_b43a3>* vector, const UnkRailNode_b43a3* value) {
    auto* self = reinterpret_cast<base::global::CRntVector<UnkCopiedRailNode>*>(vector);
    auto* node = reinterpret_cast<const UnkCopiedRailNode*>(value);
    u32 n = self->count;
    u32 old_capacity = self->capacity;
    u32 new_capacity = old_capacity;
    if (old_capacity <= n && self->step != 0)
        new_capacity = (n / self->step + 1) * self->step;
    if (static_cast<s32>(n) >= static_cast<s32>(new_capacity))
        for (;;) {
        }
    UnkCopiedRailNode* p;
    if (old_capacity < new_capacity) {
        p = static_cast<UnkCopiedRailNode*>(
            self->allocator->Allocate((u64)new_capacity * sizeof(UnkCopiedRailNode), 8, self->flags));
        if (UnkCopiedRailNode* src = self->data) {
            UnkCopiedRailNode* dst = p;
            for (u32 i = 0; i < self->count; ++i, ++dst, ++src) {
                src->MoveTo(dst);
                src->Destroy();
            }
            self->allocator->Free(self->data);
        }
        n = self->count;
        self->data = p;
        self->capacity = new_capacity;
    } else {
        p = self->data;
    }
    new (&p[n]) UnkCopiedRailNode(*node);
    ++self->count;
}
