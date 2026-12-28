// Unit 2200 (CCutSceneDef hint): appends a record (two string ids and a word) under a string id key
// to a keyed array, growing it when full.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/UnkCutSceneRecord_lc8bec8.h"
#include "game/UnkTU2200.h"
#include "types.h"

using base::global::CStrId;

void fn_7100c904ac(UnkCutSceneRecordArrays_lc8bec8* self, const CStrId* key,
                   const UnkCutSceneRecord_lc8bec8* record) {
    if (self->count == self->capacity)
        fn_7100c8bec8(self, self->step + self->count);
    new (&self->keys[self->count]) CStrId(*key);
    new (&self->values[self->count]) UnkCutSceneRecord_lc8bec8(*record);
    ++self->count;
}
