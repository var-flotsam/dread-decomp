// Unit 2200 (CCutSceneDef hint): copy-constructs a keyed array of cut-scene records (two string ids
// and a word, plus string id keys).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/UnkCutSceneRecord_lc8bec8.h"
#include "game/UnkTU2200.h"
#include "types.h"

using base::global::CStrId;

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100c8bd98(UnkCutSceneRecordArrays_lc8bec8* self, const UnkCutSceneRecordArrays_lc8bec8* other) {
    self->keys = nullptr;
    self->count = 0;
    self->capacity = 0;
    self->values = nullptr;
    self->step = other->step;
    self->flags = other->flags;
    self->allocator = other->allocator;
    fn_7100c8bec8(self, other->count);
    self->count = other->count;
    for (u64 i = 0; i < self->count; ++i)
        new (&self->values[i]) UnkCutSceneRecord_lc8bec8(other->values[i]);
    self->count = other->count;
    for (u64 i = 0; i < self->count; ++i)
        new (&self->keys[i]) CStrId(other->keys[i]);
}
