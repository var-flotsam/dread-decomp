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
#include "game/UnkTU63.h"
#include "types.h"
#include "base/UnkVtableList.h"

using base::UnkStrIdMemberOf;

struct UnkStrPair_0x10;

// Room for a pair that is destroyed through fn_710008d8e8.
union UnkPairSlot_l088360 {
    UnkStrIdPathPair pair;
    UnkPairSlot_l088360() {}
    ~UnkPairSlot_l088360() {}
};

struct UnkRegistryString_l088360 {
    u8 pad_0x0[0x30];
    u64 hash;  // 0x30
};

// A path id and the link to the next one.
struct UnkListedPath_l088360 {
    UnkStrIdMemberOf<g_file_path_pool> id;
    UnkListedPath_l088360* next;
};

struct UnkFilePathList_l088360 : base::UnkVtableList<UnkListedPath_l088360> {
    UnkFilePathList_l088360() {
        vtable = &g_unk_7101a1b030[2];
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkFilePathList_l088360() {
        vtable = &g_unk_7101a1b030[2];
        for (UnkListedPath_l088360* n = head; n;) {
            UnkListedPath_l088360* next = n->next;
            n->id.~UnkStrIdMemberOf();
            allocator->Free(n);
            n = next;
        }
    }
};

// A node of a list of id and path pairs.
struct UnkListedPair_l088360 {
    UnkStrIdPathPair pair;
    UnkListedPair_l088360* next;
};

class UnkRegistryHandler_l088360 {
public:
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const void* vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual u32 vf_0x80(UnkListedPath_l088360* path, u32 a, bool b, u32 c, UnkFilePathList_l088360* out);
};

struct UnkRegistryNode_l088360 {
    UnkRegistryString_l088360* key;
    UnkRegistryHandler_l088360* value;  // 0x8
    u8 pad_0x10[0x10];
    UnkRegistryNode_l088360* next;  // 0x20
};

struct UnkRegistry_l088360 {
    u8 pad_0x0[0x18];
    UnkRegistryNode_l088360** buckets;  // 0x18
    u32 count;                        // 0x20
    u32 capacity;                     // 0x24
    u8 pad_0x28[0x38];
    void* context;                    // 0x60
    void (*on_error)(void* context, UnkRegistryHandler_l088360* handler, u32 result);  // 0x68
};

struct UnkRegistryKey_l088360 {
    UnkRegistryString_l088360* id;
    UnkListedPath_l088360 path;
};


// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100088360(UnkRegistry_0x70* registry, const UnkStrPair_0x10* key_, u32 kind, bool recursive, bool flag,
                   void* out_) {
    auto* self = reinterpret_cast<UnkRegistry_l088360*>(registry);
    auto* key = reinterpret_cast<const UnkRegistryKey_l088360*>(key_);
    auto* out = static_cast<base::UnkVtableList<UnkListedPair_l088360>*>(out_);
    if (!self->count)
        return false;
    UnkRegistryString_l088360* id = key->id;
    u32 i = ((u32)(id->hash >> 32) ^ (u32)id->hash) % self->capacity;
    UnkRegistryNode_l088360** bucket = &self->buckets[i];
    if (!bucket)
        return false;
    UnkRegistryNode_l088360* node = *bucket;
    for (; node; node = node->next) {
        if (node->key == id)
            break;
    }
    if (!node)
        return false;
    UnkRegistryHandler_l088360* handler = node->value;
    if (!handler)
        return false;
    UnkFilePathList_l088360 found;
    u32 result = handler->vf_0x80(const_cast<UnkListedPath_l088360*>(&key->path), kind, recursive, flag, &found);
    bool ok = false;
    if (result == 0) {
        ok = true;
        for (UnkListedPath_l088360* n = found.head; n; n = n->next) {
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
