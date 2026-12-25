// Unit 2648: looks up the entry of a string-id map for a resource key (as fn_710103edc0 turns it into an
// id); unless the entry is locked, notifies it and erases it. Returns whether there was one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkResKey.h"
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "game/UnkTU2648.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;

struct UnkIdMap_l03f804;
struct UnkIdNode_l03f804;

// The value a node holds.
struct UnkEntry_l03f97c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();

    u8 unk_0x8[0x4c];
    u32 locked;  // 0x54
    u8 unk_0x58[0x588];
};
static_assert(__builtin_offsetof(UnkEntry_l03f97c, locked) == 0x54, "locked");

// A node of the map: its key, its value, the bucket chain at +0x5e8.
struct UnkIdNode_l03f97c {
    StringPoolEntry* key;
    UnkEntry_l03f97c value;     // 0x8
    UnkIdNode_l03f97c* chain;  // 0x5e8
};
static_assert(__builtin_offsetof(UnkIdNode_l03f97c, chain) == 0x5e8, "chain");

struct UnkIdMap_l03f97c {
    u8 unk_0x0[0x10];
    UnkIdNode_l03f97c** buckets;  // 0x10
    u32 count;                    // 0x18
    u32 capacity;                 // 0x1c: the hash modulus

    bool Contains(StringPoolEntry* key) const {
        if (!count)
            return false;
        u32 i = key->Hash() % capacity;
        UnkIdNode_l03f97c** slot = buckets + i;
        if (!slot)
            return false;
        for (UnkIdNode_l03f97c* n = *slot; n; n = n->chain)
            if (n->key == key)
                return true;
        return false;
    }
    UnkEntry_l03f97c* At(StringPoolEntry* key) const {
        u32 i = key->Hash() % capacity;
        UnkIdNode_l03f97c* n = buckets[i];
        while (n->key != key)
            n = n->chain;
        return &n->value;
    }
};

bool fn_710103f97c(UnkIdMap_l03f97c* self, const UnkResKey& key) {
    CStrId id = fn_710103edc0(key);
    if (!self->Contains(id.data))
        return false;
    UnkEntry_l03f97c* entry = self->At(id.data);
    if (!entry->locked) {
        entry->vf_0x28();
        fn_710103f804(reinterpret_cast<UnkIdMap_l03f804*>(self), &id);
    }
    return true;
}
