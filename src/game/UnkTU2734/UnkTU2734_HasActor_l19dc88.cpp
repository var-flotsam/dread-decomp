// Unit 2734: whether the table of actors keyed by their definition's key object holds the given
// actor and, if asked, whether its entry is active.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "types.h"

struct UnkActor341;

struct UnkActorDefKey_b43a3 {
    u8 pad_0x0[0x30];
    u32 hash_lo;
    u32 hash_hi;
};

struct UnkActorDef_b43a3 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x90];
    UnkActorDefKey_b43a3* key;  // 0x98
};

struct UnkActorWithDef_b43a3 {
    u8 pad_0x0[0x28];
    UnkActorDef_b43a3* def;  // 0x28
};

struct UnkActorEntry_b43a3 {
    UnkActor341* actor;
    u32 field_0x8;
    u8 active;
    u64 payload;  // 0x10
};

struct UnkActorNode_l19dc88 {
    UnkActorDefKey_b43a3* key;
    u8 pad_0x8[0x8];
    UnkActorEntry_b43a3* entries;  // 0x10
    u32 entry_count;  // 0x18
    u8 pad_0x1c[0x1c];
    u32 active_count;  // 0x38
    u8 pad_0x3c[0x14];
    UnkActorNode_l19dc88* next;  // 0x50

    UnkActorEntry_b43a3* Find(const void* actor) {
        if (entry_count == 0)
            return nullptr;
        UnkActorEntry_b43a3* it = entries;
        UnkActorEntry_b43a3* end = it + entry_count;
        do {
            UnkActorEntry_b43a3* entry = it++;
            if (entry->actor == actor)
                return entry;
        } while (it != end);
        return nullptr;
    }
};

struct UnkActorTable_l19dc88 {
    u8 pad_0x0[0x10];
    UnkActorNode_l19dc88** buckets;  // 0x10
    u32 count;  // 0x18
    u32 bucket_count;  // 0x1c

    UnkActorNode_l19dc88* FindNode(const UnkActorDefKey_b43a3* key) {
        if (count == 0)
            return nullptr;
        u32 hash = key->hash_lo ^ key->hash_hi;
        UnkActorNode_l19dc88** bucket = buckets + hash % bucket_count;
        if (!bucket)
            return nullptr;
        for (UnkActorNode_l19dc88* node = *bucket; node; node = node->next) {
            if (node->key == key)
                return node;
        }
        return nullptr;
    }
};

struct UnkSubAreaGuiCache;

bool fn_710119dc88(UnkSubAreaGuiCache* cache, void* subject, bool active_only) {
    UnkActorTable_l19dc88* self = reinterpret_cast<UnkActorTable_l19dc88*>(cache);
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
    UnkActorNode_l19dc88** bucket = self->buckets + index;
    if (!bucket)
        return false;
    UnkActorNode_l19dc88* node = *bucket;
    for (;; node = node->next) {
        if (!node)
            return false;
        if (node->key == key)
            break;
    }
    UnkActorEntry_b43a3* entry = node->Find(actor);
    bool found = entry != nullptr;
    if (found && active_only)
        found = entry->active != 0;
    return found;
}
