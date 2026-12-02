// A unit of tools/tu_map.py (63, no reliable name; the registry of base/UnkRegistry.h): the paths a registry's
// handler lists at a path, each paired with the handler's id and appended to `out`. The handler is the one
// stored under the path's id in the registry's chained map. Names and layouts are placeholders.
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
union UnkPairSlot_b0248 {
    UnkStrIdPathPair pair;
    UnkPairSlot_b0248() {}
    ~UnkPairSlot_b0248() {}
};

struct UnkRegistryString_b0248 {
    u8 pad_0x0[0x30];
    u64 hash;  // 0x30
};

// A path id and the link to the next one.
struct UnkListedPath_b0248 {
    UnkStrIdMemberOf<g_file_path_pool> id;
    UnkListedPath_b0248* next;
};

struct UnkFilePathList_b0248 : base::UnkVtableList<UnkListedPath_b0248> {
    UnkFilePathList_b0248() {
        vtable = &g_unk_7101a1b030[2];
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkFilePathList_b0248() {
        vtable = &g_unk_7101a1b030[2];
        for (UnkListedPath_b0248* n = head; n;) {
            UnkListedPath_b0248* next = n->next;
            n->id.~UnkStrIdMemberOf();
            allocator->Free(n);
            n = next;
        }
    }
};

// A node of a list of id and path pairs.
struct UnkListedPair_b0248 {
    UnkStrIdPathPair pair;
    UnkListedPair_b0248* next;
};

class UnkRegistryHandler_b0248 {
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
    virtual u32 vf_0x80(UnkListedPath_b0248* path, u32 a, bool b, u32 c, UnkFilePathList_b0248* out);
};

struct UnkRegistryNode_b0248 {
    UnkRegistryString_b0248* key;
    UnkRegistryHandler_b0248* value;  // 0x8
    u8 pad_0x10[0x10];
    UnkRegistryNode_b0248* next;  // 0x20
};

struct UnkRegistry_b0248 {
    u8 pad_0x0[0x18];
    UnkRegistryNode_b0248** buckets;  // 0x18
    u32 count;                        // 0x20
    u32 capacity;                     // 0x24
    u8 pad_0x28[0x38];
    void* context;                    // 0x60
    void (*on_error)(void* context, UnkRegistryHandler_b0248* handler, u32 result);  // 0x68
};

struct UnkRegistryKey_b0248 {
    UnkRegistryString_b0248* id;
    UnkListedPath_b0248 path;
};


// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100088360(UnkRegistry_0x70* registry, const UnkStrPair_0x10* key_, u32 kind, bool recursive, bool flag,
                   void* out_) {
    auto* self = reinterpret_cast<UnkRegistry_b0248*>(registry);
    auto* key = reinterpret_cast<const UnkRegistryKey_b0248*>(key_);
    auto* out = static_cast<base::UnkVtableList<UnkListedPair_b0248>*>(out_);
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
            UnkPairSlot_b0248 temp;
            fn_710008d88c(&temp.pair, handler->vf_0x18(), &n->id);
            auto* item = static_cast<UnkListedPair_b0248*>(
                out->allocator->Allocate(sizeof(UnkListedPair_b0248), 8, out->flags));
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
