// A unit of tools/tu_map.py (63, no reliable name; the registry of base/UnkRegistry.h): the paths a registry's
// handler lists at a path, each paired with the handler's id and appended to `out`. The handler is the one
// stored under the path's id in the registry's chained map.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/UnkRegistry.h"
#include "base/UnkStrIdPathPair.h"
#include "base/global/CRntVector.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/global/CFilePathStrId.h"
#include "game/UnkFilePathList_b0248.h"
#include "game/UnkListedPath_b0248.h"
#include "game/UnkRegistryHandler_b0248.h"
#include "game/UnkRegistryNode_b0248.h"
#include "game/UnkRegistryString_b0248.h"
#include "game/UnkRegistry_b0248.h"
#include "game/UnkTU63.h"
#include "types.h"
#include "base/UnkVtableList.h"

struct UnkStrPair_0x10;

// Room for a pair that is destroyed through fn_710008d8e8.
union UnkPairSlot_l088360 {
    UnkStrIdPathPair pair;
    UnkPairSlot_l088360() {}
    ~UnkPairSlot_l088360() {}
};

// A node of a list of id and path pairs.
struct UnkListedPair_l088360 {
    UnkStrIdPathPair pair;
    UnkListedPair_l088360* next;
};

struct UnkRegistryKey_l088360 {
    UnkRegistryString_b0248* id;
    UnkListedPath_b0248 path;
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100088360(UnkRegistry_0x70* registry, const UnkStrPair_0x10* key_, u32 kind, bool recursive, bool flag,
                   void* out_) {
    auto* self = reinterpret_cast<UnkRegistry_b0248*>(registry);
    auto* key = reinterpret_cast<const UnkRegistryKey_l088360*>(key_);
    auto* out = static_cast<base::UnkVtableList<UnkListedPair_l088360>*>(out_);
    if (!self->count)
        return false;
    UnkRegistryString_b0248* id = key->id;
    u32 i = ((u32)(id->hash >> 32) ^ (u32)id->hash) % self->capacity;
    UnkRegistryNode_b0248** bucket = &self->buckets[i];
    if (!bucket)
        return false;
    UnkRegistryNode_b0248* node = *bucket;
    for (; node; node = node->next) {
        if (node->key == id)
            break;
    }
    if (!node)
        return false;
    UnkRegistryHandler_b0248* handler = node->value;
    if (!handler)
        return false;
    UnkFilePathList_b0248 found;
    u32 result = handler->vf_0x80(const_cast<UnkListedPath_b0248*>(&key->path), kind, recursive, flag, &found);
    bool ok = false;
    if (result == 0) {
        ok = true;
        for (UnkListedPath_b0248* n = found.head; n; n = n->next) {
            UnkPairSlot_l088360 temp;
            fn_710008d88c(&temp.pair, handler->vf_0x18(), &n->id);
            auto* item = static_cast<UnkListedPair_l088360*>(
                out->allocator->Allocate(sizeof(UnkListedPair_l088360), 8, out->flags));
            if (item) {
                fn_710008d830(&item->pair, &temp.pair);
                item->next = nullptr;
                out->PushBack(item);
            }
            fn_710008d8e8(&temp.pair);
        }
    } else if (result != 1 && self->on_error) {
        self->on_error(self->context, handler, result);
    }
    return ok;
}
