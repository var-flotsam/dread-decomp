// Unit 2572 of tools/tu_map.py: fn_7100ecab20 caches every unloaded factory resource, loads the sub-area
// manager's files and then the files listed under a given path through the file device.
// Names and layouts are placeholders.
#include "base/UnkDestructors.h"
#include "base/UnkFilePathList.h"
#include "base/UnkListedPath.h"
#include "base/UnkResPathVec.h"
#include "base/file/CPackManagerDevice.h"
#include "base/file/UnkFileDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/ChainedHashSet.h"
#include "game/UnkTU0.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU344.h"
#include "game/UnkTU63.h"
#include "types.h"

using base::global::CFilePathStrId;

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

using UnkFactoryMap_ecab20 = base::global::ChainedHashSet<UnkFactoryNode_ecab20>;

struct UnkFactory_ecab20 {
    u8 pad_0x0[0x10];
    UnkFactoryMap_ecab20 entries;  // 0x10
};

// Stops (node null) at the end or once the map has changed.
struct UnkFactoryIter_ecab20 {
    UnkFactoryNode_ecab20* node;
    UnkFactoryMap_ecab20* map;
    u32 version;
    u32 bucket;

    explicit UnkFactoryIter_ecab20(UnkFactoryMap_ecab20* m)
        : node(m->first_node), map(m), version(m->version), bucket(m->first_bucket) {}

    void Next() {
        // Keeps the version read from the map on the paths that made no call.
        asm volatile("" ::: "memory");
        if (map->version != version) {
            node = nullptr;
            return;
        }
        node = node->next;
        if (node)
            return;
        while (++bucket < map->buckets.count) {
            node = map->buckets.data[bucket];
            if (node)
                return;
        }
        node = nullptr;
    }
};

struct UnkSubAreaPaths_ecab20 {
    u8 pad_0x0[0x388];
    base::global::CRntVector<CFilePathStrId> paths;  // 0x388
};

struct UnkLoader_ecab20 {
    u8 pad_0x0[0xa8];
    UnkResPathVec loaded;  // 0xa8
    CFilePathStrId path;   // 0xd0
};
static_assert(__builtin_offsetof(UnkLoader_ecab20, path) == 0xd0, "layout");

inline base::file::UnkFileDevice* FileDevice_ecab20() {
    base::file::UnkFileDevice* device = g_unk_7101d4d828;
    if (!device) {
        device = static_cast<base::file::UnkFileDevice*>(AllocateObject(0x1348, 0x3f));
        fn_71000893a8(device);
        g_unk_7101d4d828 = device;
    }
    return device;
}

inline UnkManager* Manager_ecab20() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return manager;
}

// Appends a counted copy of `id` (PushBack's growth, including its hang).
inline void Append_ecab20(UnkResPathVec* v, const CFilePathStrId* id) {
    u32 n = v->count;
    u32 c = v->capacity;
    if (c <= n && v->step != 0)
        c = (n / v->step + 1) * v->step;
    if ((s32)n >= (s32)c)
        for (;;) {
        }
    fn_7100018450(v, c);
    CFilePathStrId* slot = &v->data[v->count];
    base::global::StringPoolEntry* d = id->data;
    slot->data = d;
    if (&g_file_path_pool->empty != d)
        ++d->ref_count;
    ++v->count;
}

// The id's text, counting the read.
inline const char* Text_ecab20(const base::UnkStrIdMemberOf<g_file_path_pool>& id) {
    ++id.data->reads;
    return id.data->string.data ? id.data->string.data : g_empty_text;
}

// CLEANUP(steering): barrier: keeps the load of the map's version after every entry, not only after the call
void fn_7100ecab20(UnkLoader_ecab20* self, const CFilePathStrId* path) {
    UnkFactory_ecab20* factory = reinterpret_cast<UnkFactory_ecab20*>(g_unk_71726a0220);
    for (UnkFactoryIter_ecab20 it(&factory->entries); it.node; it.Next()) {
        UnkFactoryEntry_ecab20* entry = it.node->value;
        if (entry && !entry->loaded)
            fn_7100ecaed8(reinterpret_cast<UnkOwner_caed8*>(self), reinterpret_cast<UnkEntry_caed8*>(entry));
    }

    UnkSubAreaPaths_ecab20* sub = reinterpret_cast<UnkSubAreaPaths_ecab20*>(Manager_ecab20());
    for (const CFilePathStrId *it = sub->paths.data, *end = it + sub->paths.count; it != end; ++it) {
        fn_7100089864(FileDevice_ecab20(), it);
        Append_ecab20(&self->loaded, it);
    }

    self->path = *path;

    UnkFilePathList list;
    fn_7100089eec(FileDevice_ecab20(), &self->path, &list);
    for (UnkListedPath* n = list.head; n; n = n->next) {
        base::file::UnkFileDevice* device = FileDevice_ecab20();
        CFilePathStrId id(Text_ecab20(n->id), true);
        fn_7100089864(device, &id);
    }
}
