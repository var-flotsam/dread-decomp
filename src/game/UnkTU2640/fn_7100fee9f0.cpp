// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkIdMap_b0213.h"
#include "types.h"

// Assignment from a map given up: the other's id taken over, then each of its nodes inserted.
UnkNamedMap_b0213* fn_7100fee9f0(UnkNamedMap_b0213* self, UnkNamedMap_b0213* other) {
    if (self == other)
        return self;
    self->id.ReleaseAndTake(other->id);
    for (const UnkNamedMapNode_b0213* it = other->head; it; it = it->next)
        self->Insert(it->key, it->value);
    return self;
}
