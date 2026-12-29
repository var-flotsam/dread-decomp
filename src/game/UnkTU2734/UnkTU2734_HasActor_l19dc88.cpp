// Unit 2734: whether the table of actors keyed by their definition's key object holds the given
// actor and, if asked, whether its entry is active.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActorDefKey_b43a3.h"
#include "game/UnkActorDef_b43a3.h"
#include "game/UnkActorEntry_b43a3.h"
#include "game/UnkActorTable_b43a3.h"
#include "game/UnkActorWithDef_b43a3.h"
#include "types.h"

static inline UnkActorEntry_b43a3* FindEntry(UnkActorNode_b43a3* node, const void* actor) {
    if (node->entry_count == 0)
        return nullptr;
    UnkActorEntry_b43a3* it = node->entries;
    UnkActorEntry_b43a3* end = it + node->entry_count;
    do {
        UnkActorEntry_b43a3* entry = it++;
        if (entry->actor == actor)
            return entry;
    } while (it != end);
    return nullptr;
}

struct UnkSubAreaGuiCache;

bool fn_710119dc88(UnkSubAreaGuiCache* cache, void* subject, bool active_only) {
    UnkActorTable_b43a3* self = reinterpret_cast<UnkActorTable_b43a3*>(cache);
    UnkActorWithDef_b43a3* actor = static_cast<UnkActorWithDef_b43a3*>(subject);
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
    UnkActorEntry_b43a3* entry = FindEntry(node, actor);
    bool found = entry != nullptr;
    if (found && active_only)
        found = entry->active != 0;
    return found;
}
