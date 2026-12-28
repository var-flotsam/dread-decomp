// CChangeStageNavMeshItemComponent unit (tools/tu_map.py): whether the last named entry of some sub-area the
// component maps is one of the object ids listed under that sub-area.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneRecords.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkNamedIds.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2611.h"
#include "types.h"

using base::UnkStrIdVec;
using base::global::CRntVector;
using base::global::CStrId;
using base::global::StringPool;
using base::global::StringPoolEntry;

struct UnkSubAreaRecord;
struct UnkSubAreaRecords;
UnkSubAreaRecord* CSubAreaManager_FindRecordByKey(UnkSubAreaRecords* self, const u64* key);

struct UnkChangeStageItem_b49a4;

// A sub-area record: the ids of its named entries.
struct UnkNavSubArea_l9b9f6c {
    u8 pad_0x0[0x150];
    CRntVector<CStrId> names;
};

// A named entry: its id at 0x50.
struct UnkNavNamedEntry_l9b9f6c {
    u8 pad_0x0[0x50];
    CStrId id;
};

// The current (sub-area id, object ids) pair of an iteration over the map: an owned copy or a
// reference into the map.
struct UnkNavIdMapIter_l9b9f6c {
    struct Ref {
        const CStrId* key;
        UnkStrIdVec* list;
    };
    union {
        Ref ref;
        UnkNamedIds value;
    };
    s32 state;

    UnkNavIdMapIter_l9b9f6c(const CStrId* key, UnkStrIdVec* list) : state(2) {
        ref.key = key;
        ref.list = list;
    }
    ~UnkNavIdMapIter_l9b9f6c() {
        if (state == 2) {
        } else if (state == 1) {
            fn_71009ba4ac(&value);
        } else {
            return;
        }
        state = 0;
    }

    const CStrId* Key() const { return state == 2 ? ref.key : reinterpret_cast<const CStrId*>(&value.name); }
    UnkStrIdVec* List() { return state == 2 ? ref.list : reinterpret_cast<UnkStrIdVec*>(&value.ids); }
    void Next() {
        ++ref.key;
        ++ref.list;
    }
};

struct UnkNavIdMap_l9b9f6c {
    UnkStrIdVec* values;
    CStrId* keys;
    u32 count;
};

struct UnkNavItemComponent_l9b9f6c {
    u8 pad_0x0[0x48];
    UnkNavIdMap_l9b9f6c map;
};

// Walks a sub-area's names from the last to the first, with room for an id of its own.
struct UnkNavNameCursor_l9b9f6c {
    CStrId own;
    CStrId* at;

    explicit UnkNavNameCursor_l9b9f6c(CRntVector<CStrId>& names) : at(names.end()) {}
};

inline bool IsEmptyEntry(const StringPoolEntry* entry) {
    return &g_string_pool->empty == entry;
}

inline bool Contains(const UnkStrIdVec* list, const StringPoolEntry* id) {
    for (u32 i = 0; i < list->count; ++i)
        if (list->data[i].data == id)
            return true;
    return false;
}

bool fn_71009b9f6c(UnkChangeStageItem_b49a4* item) {
    UnkNavItemComponent_l9b9f6c* self = reinterpret_cast<UnkNavItemComponent_l9b9f6c*>(item);
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }

    UnkNavIdMap_l9b9f6c& map = self->map;
    for (UnkNavIdMapIter_l9b9f6c it(map.keys, map.values); it.ref.key != &map.keys[map.count]; it.Next()) {
        UnkNavSubArea_l9b9f6c* subArea = reinterpret_cast<UnkNavSubArea_l9b9f6c*>(CSubAreaManager_FindRecordByKey(
            reinterpret_cast<UnkSubAreaRecords*>(manager), reinterpret_cast<const u64*>(it.Key())));
        if (!subArea)
            continue;
        for (UnkNavNameCursor_l9b9f6c name(subArea->names); name.at != subArea->names.begin();
             --name.at) {
            UnkNavNamedEntry_l9b9f6c* entry = reinterpret_cast<UnkNavNamedEntry_l9b9f6c*>(
                fn_7100fab838(reinterpret_cast<UnkSubareaNamedList*>(subArea), name.at - 1));
            CStrId id = entry->id;
            if (!IsEmptyEntry(id.data))
                return Contains(it.List(), id.data);
        }
    }
    return false;
}
