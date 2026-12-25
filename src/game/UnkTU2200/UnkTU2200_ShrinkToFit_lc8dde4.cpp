// CCutSceneDef's unit (tools/tu_map.py unit 2200): shrinks two parallel arrays (0x18-byte records of two
// string ids and a word, and a string id per record) to the count they share: the records are moved over, the
// ids copied.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkCutSceneRecord_lc8bec8.h"
#include "types.h"

using base::global::CStrId;

// Takes the string `from` holds into an id slot that holds none yet, leaving `from` empty.
static inline void MoveInto(CStrId* slot, CStrId& from) {
    slot->data = from.data;
    from.data = &g_string_pool->empty;
}

void fn_7100c8dde4(UnkCutSceneRecordArrays_lc8bec8* self) {
    if (self->count == self->capacity)
        return;
    UnkCutSceneRecord_lc8bec8* records = static_cast<UnkCutSceneRecord_lc8bec8*>(self->allocator->Allocate(
        (u64)self->count * sizeof(UnkCutSceneRecord_lc8bec8), 8, self->flags));
    CStrId* keys = static_cast<CStrId*>(self->allocator->Allocate((u64)self->count * sizeof(CStrId), 8, self->flags));
    if (UnkCutSceneRecord_lc8bec8* old = self->values) {
        UnkCutSceneRecord_lc8bec8* dst = records;
        for (u32 i = 0; i < self->count; ++i, ++dst, ++old) {
            MoveInto(&dst->id, old->id);
            MoveInto(&dst->name, old->name);
            dst->field_0x10 = old->field_0x10;
            old->~UnkCutSceneRecord_lc8bec8();
        }
        self->allocator->Free(self->values);
    }
    if (CStrId* old = self->keys) {
        CStrId* dst = keys;
        for (u32 i = 0; i < self->count; ++i, ++old, ++dst) {
            new (dst) CStrId(*old);
            old->Reset();
        }
        self->allocator->Free(self->keys);
    }
    self->values = records;
    self->keys = keys;
    self->capacity = self->count;
}
