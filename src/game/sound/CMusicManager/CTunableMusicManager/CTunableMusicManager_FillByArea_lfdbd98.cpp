// sound::CMusicManager::CTunableMusicManager's unit: fills two requests from the music definitions of the
// current scenario and area for one kind of music.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/UnkPooledId.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2640.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/UnkMusicPathVec.h"
#include "types.h"

using base::global::CStrId;

// The names of the music kinds.
extern const char* const g_unk_7101cac300[] __attribute__((visibility("hidden")));

// One item of a kind's list: which request it sets, its file paths and the request's settings.
struct UnkMusicItem_fdbd98 {
    u32 kind;  // 0: the first request, 1: the second
    u8 pad_0x4[0x4];
    UnkPathVec_b0019 paths;  // 0x8
    u32 field_0x30;
    u32 field_0x34;
    u32 field_0x38;
    u32 field_0x3c;
    u32 field_0x40;
    u32 field_0x44;
    u32 field_0x48;
    bool field_0x4c;
    u8 pad_0x4d[0x2b];
};
static_assert(sizeof(UnkMusicItem_fdbd98) == 0x78, "UnkMusicItem_fdbd98 layout");

struct UnkMusicKindNode_fdbd98 {
    CStrId key;
    u8 pad_0x8[0x8];
    base::global::CRntVector<UnkMusicItem_fdbd98> items;  // 0x10
    u8 pad_0x38[0x10];
    UnkMusicKindNode_fdbd98* next;  // 0x48
};

// An area's definitions: its kinds by name.
struct UnkMusicArea_fdbd98 {
    u8 pad_0x0[0x8];
    UnkChainedMap kinds;  // 0x8
    u8 pad_0x50[0x10];
};

struct UnkMusicAreaNode_fdbd98 {
    CStrId key;
    UnkMusicArea_fdbd98 value;      // 0x8
    UnkMusicAreaNode_fdbd98* next;  // 0x68
};

// A scenario's definitions: its areas by name.
struct UnkMusicScenario_fdbd98 {
    u8 pad_0x0[0x8];
    UnkChainedMap areas;  // 0x8
    u8 pad_0x50[0x10];
};

struct UnkMusicScenarioRefNode_fdbd98 {
    CStrId key;
    UnkMusicScenario_fdbd98* value;  // 0x8
    u8 pad_0x10[0x10];
    UnkMusicScenarioRefNode_fdbd98* next;  // 0x20
};

struct UnkMusicScenarioNode_fdbd98 {
    CStrId key;
    UnkMusicScenario_fdbd98 value;      // 0x8
    UnkMusicScenarioNode_fdbd98* next;  // 0x68
};

// The request as this function fills it.
struct UnkMusicRequestView_fdbd98 {
    u32 channel;
    u32 field_0x4;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;
    u32 field_0x18;
    u32 field_0x1c;
    u32 field_0x20;
    u8 pad_0x24;
    bool field_0x25;
    UnkPathVec_b0019 files;  // 0x28
};

struct UnkMusicCounted_fdbd98 {
    u32 value;
};

template <class Node>
static inline Node* FindNode(UnkChainedMap& map, const CStrId& id) {
    if (map.buckets.count == 0)
        return nullptr;
    u32 index = id.Hash() % map.buckets.capacity;
    UnkMapNode** bucket = map.buckets.data + index;
    if (!bucket)
        return nullptr;
    for (Node* node = reinterpret_cast<Node*>(*bucket); node; node = node->next) {
        if (node->key == id)
            return node;
    }
    return nullptr;
}

// The kind of an area with that name.
static inline UnkMusicKindNode_fdbd98* FindKind(UnkChainedMap& map, const char* name) {
    CStrId id(name, true);
    if (map.buckets.count != 0) {
        u32 index = id.Hash() % map.buckets.capacity;
        if (UnkMapNode** bucket = map.buckets.data + index) {
            for (UnkMusicKindNode_fdbd98* node = reinterpret_cast<UnkMusicKindNode_fdbd98*>(*bucket); node;
                 node = node->next) {
                if (node->key == id)
                    return node;
            }
        }
    }
    return nullptr;
}

// Assigns a file path id (CStrId's assignment, on the file-path pool).
inline void AssignPath_fdbd98(UnkPooledId<&g_file_path_pool>& dst,
                                     const UnkPooledId<&g_file_path_pool>& src) {
    using base::global::StringPool;
    using base::global::StringPoolEntry;
    if (dst.data != src.data) {
        StringPoolEntry* d = src.data;
        StringPool* pool = g_file_path_pool;
        if (d != &pool->empty)
            ++d->ref_count;
        if (dst.data != &pool->empty) {
            --dst.data->ref_count;
            if (dst.data->ref_count == 0)
                StringPool_Release(pool, dst.data);
        }
        dst.data = d;
    }
}

// Appends a default record and returns it.
static inline UnkPathRecord_b0019& AddPath(UnkPathVec_b0019& v) {
    u32 n = v.count + 1;
    fn_7100456980(&v, n);
    for (u32 i = v.count; i < n; ++i)
        fn_7100456ac0(reinterpret_cast<UnkPathRecord*>(&v.data[i]));
    v.count = n;
    UnkPathRecord_b0019* end = &v.data[n];
    return n ? end[-1] : *end;
}

static inline void ClearPaths(UnkPathVec_b0019& paths) {
    for (u64 i = 0; i < paths.count; ++i)
        paths.data[i].~UnkPathRecord_b0019();
    paths.count = 0;
}

static inline const char* KindName(s32 kind) {
    if (static_cast<u32>(kind) <= 7)
        return g_unk_7101cac300[kind];
    return g_empty_text;
}

void fn_7100fdbd98(void* manager, s32 slot, s32 kind, void* a, void* b, void* c, void* d) {
    UnkMusicManager* self = static_cast<UnkMusicManager*>(manager);
    UnkMusicRequestView_fdbd98* first = static_cast<UnkMusicRequestView_fdbd98*>(a);
    UnkMusicRequestView_fdbd98* second = static_cast<UnkMusicRequestView_fdbd98*>(b);
    static_cast<base::global::CRntVector<UnkMusicCounted_fdbd98>*>(c)->count = 0;
    static_cast<base::global::CRntVector<UnkMusicCounted_fdbd98>*>(d)->count = 0;
    ClearPaths(first->files);
    ClearPaths(second->files);

    UnkGameManager* game = g_unk_7101d47310;
    UnkMusicScenario_fdbd98* scenario;
    if (UnkMusicScenarioRefNode_fdbd98* node =
            FindNode<UnkMusicScenarioRefNode_fdbd98>(self->map_1, game->field_0x2238)) {
        scenario = node->value;
        if (!scenario)
            return;
    } else if (FindNode<UnkMusicScenarioNode_fdbd98>(self->map_3, game->field_0x2238)) {
        scenario = &FindNode<UnkMusicScenarioNode_fdbd98>(self->map_3, game->field_0x2238)->value;
    } else {
        return;
    }

    CStrId area_name = game->field_0x2230;
    UnkMusicAreaNode_fdbd98* area = FindNode<UnkMusicAreaNode_fdbd98>(scenario->areas, area_name);
    if (!area)
        area = FindNode<UnkMusicAreaNode_fdbd98>(scenario->areas, GameManagerIdTable().field_0xd88);
    if (!area)
        return;
    UnkMusicKindNode_fdbd98* defs =
        FindKind(area->value.kinds, KindName(kind));
    if (!defs)
        return;

    for (u32 i = 0; i < defs->items.count; ++i) {
        const UnkMusicItem_fdbd98& item = defs->items.data[i];
        if (item.kind > 1)
            return;
        UnkMusicRequestView_fdbd98* request = item.kind == 0 ? first : second;
        request->field_0x4 = item.field_0x48;
        request->field_0x10 = item.field_0x30;
        request->field_0xc = item.field_0x34;
        request->channel = 6;
        request->field_0x8 = item.field_0x38;
        request->field_0x14 = item.field_0x3c;
        request->field_0x18 = item.field_0x40;
        request->field_0x1c = item.field_0x44;
        request->field_0x25 = item.field_0x4c;
        for (u64 j = 0; j < item.paths.count; ++j) {
            const UnkPathRecord_b0019* paths = item.paths.data;
            UnkPathRecord_b0019& path = AddPath(request->files);
            AssignPath_fdbd98(path.id, paths[j].id);
            path.field_0x8.z = paths[j].field_0x8.z;
            path.field_0x8.x = paths[j].field_0x8.x;
            path.field_0x8.y = paths[j].field_0x8.y;
        }
    }
}
