// Unit 2734 (tools/tu_map.py, no name hint): a table of actors keyed by their definition's key object
// (CActorDef at actor +0x28, key at +0x98, hashed by the xor of its two words at +0x30 into a
// chained bucket array). Activating an actor finds its node and its entry; an entry not yet active is
// marked active, its word cleared, the node's active count raised, and the actor is shut down
// (fn_7100232a48) and handed to fn_7100232654 with the entry's payload.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActorDefKey_b43a3.h"
#include "game/UnkActorDef_b43a3.h"
#include "game/UnkActorEntry_b43a3.h"
#include "game/UnkActorTable_b43a3.h"
#include "game/UnkActorWithDef_b43a3.h"
#include "types.h"

struct UnkActor341;
// As src/game/CActor/CActor_ShutdownComponents.cpp defines it.
void fn_7100232a48(UnkActor341* self);
void fn_7100232654(UnkActor341* actor, void* payload);

typedef u32 AliasU32_b43a3;

bool fn_710119dd94(UnkActorTable_b43a3* self, UnkActorWithDef_b43a3* actor) {
    UnkActorDef_b43a3* def = actor->def;
    if (!def)
        return false;
    if (!fn_710009d50c(def->refl_GetDynamicClass(), fn_7100254b14()))
        return false;
    if (self->count == 0)
        return false;
    UnkActorDefKey_b43a3* key = def->key;
    u32 hash = key->hash_lo ^ key->hash_hi;
    u32 index = hash % self->bucket_count;
    UnkActorNode_b43a3** bucket = self->buckets + index;
    if (!bucket)
        return false;
    UnkActorNode_b43a3* node = *bucket;
    for (;; node = node->next) {
        if (!node)
            return false;
        if (node->key == key)
            break;
    }
    UnkActorEntry_b43a3* e = node->Find(actor);
    if (!e || e->active)
        return false;
    ++*reinterpret_cast<AliasU32_b43a3*>(&node->active_count);  // the original reloads the entry after it
    e->active = 1;
    e->field_0x8 = 0;
    fn_7100232a48(e->actor);
    fn_7100232654(e->actor, &e->payload);
    return true;
}
