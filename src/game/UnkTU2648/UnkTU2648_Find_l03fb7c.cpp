// Unit 2648: the entry of a string-id map for a resource key (as fn_710103edc0 turns it into an id),
// or null when there is none or the key's type or path is empty.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkResKey.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "game/UnkTU2648.h"
#include "types.h"

using base::global::CStrId;

struct UnkIdMap_l03fb7c;

// The value a node holds (0x5d0 bytes).
struct UnkEntry_l03fb7c {
    u8 unk_0x0[0x5d0];
};

using UnkMap_l03fb7c = base::global::CRntDictionary<CStrId, UnkEntry_l03fb7c>;
static_assert(__builtin_offsetof(UnkMap_l03fb7c::TNode, bucket_next) == 0x5e8, "chain");

UnkEntry_l03fb7c* fn_710103fb7c(UnkIdMap_l03fb7c* map, const UnkResKey& key) {
    const auto* self = reinterpret_cast<const UnkMap_l03fb7c*>(map);
    if (key.type.data == &g_string_pool->empty || key.path.data == &g_file_path_pool->empty)
        return nullptr;
    CStrId id = fn_710103edc0(key);
    UnkMap_l03fb7c::TNode* node = self->FindNode(id);
    return node ? &node->value : nullptr;
}
