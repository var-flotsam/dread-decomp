// SCameraRailNode's unit (tools/tu_map.py): inserts a copy of a camera-rail node (0x58 bytes: vtable,
// three words, a callback set) at an index of an array of them, moving the later nodes up one place
// (growing the array first when it is full); inserting at the end appends.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/SCameraRailNode.h"
#include "game/UnkCopiedRailNode.h"
#include "types.h"

using UnkRailNodes_lc0c10c = base::global::CRntVector<UnkCopiedRailNode>;

void fn_7100c0c10c(UnkInsertTarget* target, const UnkArgObj* obj, u32 value) {
    UnkRailNodes_lc0c10c* self = reinterpret_cast<UnkRailNodes_lc0c10c*>(target);
    const UnkCopiedRailNode* node = reinterpret_cast<const UnkCopiedRailNode*>(obj);
    u32 index = value;
    u32 n = self->count;
    if (n == index) {
        fn_7100c090cc(reinterpret_cast<base::global::CRntVector<UnkRailNode_b43a3>*>(self),
                      reinterpret_cast<const UnkRailNode_b43a3*>(node));
        return;
    }
    if (self->capacity <= n && self->step != 0) {
        u32 grown = self->GrownCapacity(n);
        if (self->capacity < grown) {
            UnkCopiedRailNode* fresh = static_cast<UnkCopiedRailNode*>(
                self->allocator->Allocate((u64)grown * sizeof(UnkCopiedRailNode), 8, self->flags));
            if (UnkCopiedRailNode* src = self->data) {
                UnkCopiedRailNode* dst = fresh;
                for (u32 i = 0; i < self->count; ++i, ++dst, ++src) {
                    src->MoveTo(dst);
                    src->Destroy();
                }
                self->allocator->Free(self->data);
            }
            n = self->count;
            self->data = fresh;
            self->capacity = grown;
        }
    }
    // The nodes from the last down to the index move up one place (the index runs through -1 when it is 0).
    for (u32 i = n - 1; i >= index; --i) {
        UnkCopiedRailNode* from = &self->data[i];
        from->MoveTo(from + 1);
        self->data[i].Destroy();
        if (i == 0)
            break;
    }
    new (&self->data[index]) UnkCopiedRailNode(*node);
    ++self->count;
}
