// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkIdMap_b0213.h"
#include "types.h"

// Copy assignment: the other's id, then each of its nodes inserted.
UnkIdMap_b0213* fn_7100fee85c(UnkIdMap_b0213* self, const UnkIdMap_b0213* other) {
    if (self == other)
        return self;
    self->id = other->id;
    for (const UnkIdMapNode_b0213* it = other->head; it; it = it->next)
        self->Insert(it->key, it->value);
    return self;
}
