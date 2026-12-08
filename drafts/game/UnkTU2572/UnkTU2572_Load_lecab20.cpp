// Unit 2572 of tools/tu_map.py: fn_7100ecab20 caches every pending factory resource, loads the
// sub-area manager's file paths and the files listed under a given path through the file device.
// Names and layouts are placeholders.
#include "base/UnkDestructors.h"
#include "base/UnkListedPath.h"
#include "base/UnkResPathVec.h"
#include "base/UnkVtableList.h"
#include "base/file/CPackManagerDevice.h"
#include "base/file/UnkFileDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU0.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU344.h"
#include "game/UnkTU63.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkFilePathList : base::UnkVtableList<UnkListedPath> {
    UnkFilePathList() {
        vtable = &g_unk_7101a1b030[2];
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkFilePathList() {
        vtable = &g_unk_7101a1b030[2];
        for (UnkListedPath* n = head; n;) {
            UnkListedPath* next = n->next;
            n->id.~UnkStrIdMemberOf();
            allocator->Free(n);
            n = next;
        }
    }
};

struct UnkOwner_caed8;
struct UnkEntry_caed8;
void fn_7100ecaed8(UnkOwner_caed8* self, UnkEntry_caed8* entry);
bool fn_7100089864(base::file::UnkFileDevice* self, const CFilePathStrId* path);

// A factory entry: skipped once loaded.
struct UnkFactoryEntry_ecab20 {
    u8 pad_0x0[0xc8];
    bool loaded;  // 0xc8
};

struct UnkFactoryNode_ecab20 {
    void* key;
    UnkFactoryEntry_ecab20* value;  // 0x8
    UnkFactoryNode_ecab20* next;    // 0x10
};

// The factory's table of entries, walked in order.
struct UnkFactory_ecab20 {
    u8 pad_0x0[0x10];
    UnkFactoryNode_ecab20** buckets;  // 0x10
    u32 bucket_count;                 // 0x18
    u8 pad_0x1c[0x1c];
    u32 first_bucket;              // 0x38
    UnkFactoryNode_ecab20* first;  // 0x40
    u8 pad_0x48[0x10];
    s32 version;  // 0x58

    // The node after `node` in walking order: its chain's next, else the next bucket's head.
    UnkFactoryNode_ecab20* Next(UnkFactoryNode_ecab20* node, u32& bucket) const {
        if (node->next)
            return node->next;
        while (++bucket < bucket_count) {
            if (UnkFactoryNode_ecab20* head = buckets[bucket])
                return head;
        }
        return nullptr;
    }
};

// Walks the factory's table; ends when the table changes under it.
struct UnkFactoryIter_ecab20 {
    UnkFactory_ecab20* factory;
    UnkFactoryNode_ecab20* node;
    u32 bucket;
    s32 version;

    explicit UnkFactoryIter_ecab20(UnkFactory_ecab20* f)
        : factory(f), node(f->first), bucket(f->first_bucket), version(f->version) {}
    void operator++() {
        if (factory->version != version) {
            node = nullptr;
            return;
        }
        node = factory->Next(node, bucket);
    }
};
static_assert(__builtin_offsetof(UnkFactory_ecab20, version) == 0x58, "layout");

struct UnkSubAreaPaths_ecab20 {
    u8 pad_0x0[0x388];
    CFilePathStrId* paths;  // 0x388
    u32 path_count;         // 0x390
};

struct UnkLoader_ecab20 {
    u8 pad_0x0[0xa8];
    UnkResPathVec loaded;  // 0xa8
    CFilePathStrId path;   // 0xd0
};
static_assert(__builtin_offsetof(UnkLoader_ecab20, path) == 0xd0, "layout");

static inline base::file::UnkFileDevice* FileDevice() {
    base::file::UnkFileDevice* device = g_unk_7101d4d828;
    if (!device) {
        device = static_cast<base::file::UnkFileDevice*>(AllocateObject(0x1348, 0x3f));
        fn_71000893a8(device);
        g_unk_7101d4d828 = device;
    }
    return device;
}

// Appends a counted copy of `id` (PushBack's growth, including its hang).
static inline void Append(UnkResPathVec* v, const CFilePathStrId& id) {
    u32 n = v->count;
    u32 c = v->capacity;
    if (c <= n && v->step != 0)
        c = (n / v->step + 1) * v->step;
    if ((s32)n >= (s32)c)
        for (;;) {
        }
    fn_7100018450(v, c);
    CFilePathStrId* slot = &v->data[v->count];
    base::global::StringPoolEntry* d = id.data;
    slot->data = d;
    if (&g_file_path_pool->empty != d)
        ++d->ref_count;
    ++v->count;
}

// The id's text, counting the read.
static inline const char* Text(const base::UnkStrIdMemberOf<g_file_path_pool>& id) {
    ++id.data->reads;
    return id.data->string.data ? id.data->string.data : g_empty_text;
}

void fn_7100ecab20(UnkLoader_ecab20* self, const CFilePathStrId* path) {
    UnkFactory_ecab20* factory = reinterpret_cast<UnkFactory_ecab20*>(g_unk_71726a0220);
    for (UnkFactoryIter_ecab20 it(factory); it.node; ++it) {
        UnkFactoryEntry_ecab20* entry = it.node->value;
        if (entry && !entry->loaded)
            fn_7100ecaed8(reinterpret_cast<UnkOwner_caed8*>(self),
                          reinterpret_cast<UnkEntry_caed8*>(entry));
    }
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    UnkSubAreaPaths_ecab20* sub = reinterpret_cast<UnkSubAreaPaths_ecab20*>(manager);
    for (const CFilePathStrId *it = sub->paths, *end = it + sub->path_count; it != end; ++it) {
        fn_7100089864(FileDevice(), it);
        Append(&self->loaded, *it);
    }

    self->path = *path;

    UnkFilePathList list;
    fn_7100089eec(FileDevice(), &self->path, &list);
    for (UnkListedPath* n = list.head; n; n = n->next) {
        base::file::UnkFileDevice* device = FileDevice();
        CFilePathStrId id(Text(n->id), true);
        fn_7100089864(device, &id);
    }
}
