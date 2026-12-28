// Unit 2648: the entry of a string-id map for a resource key (as fn_710103edc0 turns it into an id),
// or null when there is none or the key's type or path is empty.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkResKey.h"
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "game/UnkTU2648.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;

// The value a node holds (0x5e0 bytes).
struct UnkEntry_l03fb7c {
    u8 unk_0x0[0x5e0];
};

// A node of the map: its key, its value, the bucket chain at +0x5e8.
struct UnkIdNode_l03fb7c {
    StringPoolEntry* key;
    UnkEntry_l03fb7c value;     // 0x8
    UnkIdNode_l03fb7c* chain;  // 0x5e8
};
static_assert(__builtin_offsetof(UnkIdNode_l03fb7c, chain) == 0x5e8, "chain");

struct UnkIdMap_l03fb7c {
    u8 unk_0x0[0x10];
    UnkIdNode_l03fb7c** buckets;  // 0x10
    u32 count;                    // 0x18
    u32 capacity;                 // 0x1c: the hash modulus

    // The node of a key, or null.
    UnkIdNode_l03fb7c* Find(StringPoolEntry* const& key) const {
        if (!count)
            return nullptr;
        u32 i = key->Hash() % capacity;
        UnkIdNode_l03fb7c** slot = buckets + i;
        if (!slot)
            return nullptr;
        UnkIdNode_l03fb7c* n = *slot;
        while (n && n->key != key)
            n = n->chain;
        return n;
    }
};

UnkEntry_l03fb7c* fn_710103fb7c(UnkIdMap_l03fb7c* self, const UnkResKey& key) {
    if (key.type.data == &g_string_pool->empty || key.path.data == &g_file_path_pool->empty)
        return nullptr;
    CStrId id = fn_710103edc0(key);
    UnkIdNode_l03fb7c* node = self->Find(id.data);
    return node ? &node->value : nullptr;
}
