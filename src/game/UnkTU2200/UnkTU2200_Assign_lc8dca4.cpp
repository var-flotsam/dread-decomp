// Unit 2200 (CCutSceneDef hint): copy-assigns a keyed array of cut-scene records (two string ids and
// a word, plus string id keys).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/UnkCutSceneRecord_lc8bec8.h"
#include "game/UnkTU2200.h"
#include "types.h"

using base::global::CStrId;

void fn_7100c8dde4(UnkCutSceneRecordArrays_lc8bec8* self);

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
UnkCutSceneRecordArrays_lc8bec8* fn_7100c8dca4(UnkCutSceneRecordArrays_lc8bec8* self,
                                                const UnkCutSceneRecordArrays_lc8bec8* other) {
    if (self == other)
        return self;
    fn_7100c88920(reinterpret_cast<UnkCutSceneTable_lc886c0*>(self));
    if (other->count != self->capacity) {
        fn_7100c8dde4(self);
        fn_7100c8bec8(self, other->count);
    }
    self->count = other->count;
    for (u64 i = 0; i < self->count; ++i) {
        UnkCutSceneRecord_lc8bec8* dst = &self->values[i];
        const UnkCutSceneRecord_lc8bec8* src = &other->values[i];
        new (dst) UnkCutSceneRecord_lc8bec8(*src);
    }
    self->count = other->count;
    for (u64 i = 0; i < self->count; ++i)
        new (&self->keys[i]) CStrId(other->keys[i]);
    return self;
}
