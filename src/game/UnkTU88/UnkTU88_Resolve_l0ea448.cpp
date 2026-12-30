// Resource registry (unit 88): the full key a key names. A path the file registry already knows is kept;
// a path with a directory keeps only its type; a bare name is looked up in the caller's path table, then in
// the registry's list of tables and then in its own.
#include "base/UnkRegistry.h"
#include "base/UnkResKey.h"
#include "base/UnkStrIdPathPair.h"
#include "base/UnkStrPair.h"
#include "base/animation/CAnimationResource.h"
#include "base/core/AssetID.h"
#include "base/core/AssetPathTable.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::core::AssetID;
using base::core::AssetPathTable;
using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;

// The path `table` finds for the key, or for the caller's base path.
struct UnkPathTable_l0173e0;
AssetID fn_710001b870(UnkPathTable_l0173e0* table, const UnkResKey* key, const CFilePathStrId* fallback);

namespace {

struct TableNode {
    AssetPathTable* table;
    TableNode* next;  // 0x8
};

// A singly linked list of tables, walked with an iterator.
struct TableList {
    TableNode* head;

    struct Iterator {
        TableNode* node;

        AssetPathTable* operator*() const { return node->table; }
        Iterator& operator++() {
            node = node->next;
            return *this;
        }
        bool operator!=(const Iterator& other) const { return node != other.node; }
    };
    Iterator begin() const { return Iterator{head}; }
    Iterator end() const { return Iterator{nullptr}; }
};

struct UnkRegistry_l0ea448 {
    u8 pad_0x0[0x118];
    AssetPathTable own_table;  // 0x118
    u8 pad_0x148[0x10];
    TableList tables;  // 0x158
};
static_assert(__builtin_offsetof(UnkRegistry_l0ea448, tables) == 0x158, "registry layout");

// Moves an asset's id into a key: each half releases its old string, then takes the other's.
inline void Take(UnkResKey& to, AssetID&& from) {
    to.type.ReleaseAndTake(from.id);
    reinterpret_cast<CFilePathStrId&>(to.path) = static_cast<CFilePathStrId&&>(from.path);
}

inline AssetID Search(AssetPathTable* table, const UnkResKey& name, const CFilePathStrId* base_path) {
    return fn_710001b870(reinterpret_cast<UnkPathTable_l0173e0*>(table), &name, base_path);
}

// The path's text, counting the read.
inline const CRntString& PathString(const CFilePathStrId& path) {
    ++path.data->reads;
    return path.data->String();
}

}  // namespace

// Whether both halves of the key are set.
inline bool IsComplete_l0ea448(const UnkResKey& key) {
    return key.type.data != &g_string_pool->empty && key.path.data != &g_file_path_pool->empty;
}

UnkResKey fn_71000ea448(UnkResRegistry* registry, const UnkResKey* key, void* a) {
    UnkRegistry_l0ea448* self = reinterpret_cast<UnkRegistry_l0ea448*>(registry);
    const AssetID* asset = reinterpret_cast<const AssetID*>(key);
    AssetPathTable* table = static_cast<AssetPathTable*>(a);
    UnkResKey found(g_empty_str_id, g_empty_file_path_id);

    UnkRegistry_0x70* files = g_unk_7101d4b5a0;
    if (!files) {
        files = static_cast<UnkRegistry_0x70*>(AllocateObject(0x70, 0x3f));
        fn_7100087388(files);
        g_unk_7101d4b5a0 = files;
    }
    bool known;
    {
        UnkStrPair_0x10 pair;
        fn_710008d2ec(&pair, &asset->path);
        known = fn_7100087850(files, &pair);
        fn_710008d8e8(reinterpret_cast<UnkStrIdPathPair*>(&pair));
    }
    if (known) {
        Take(found, AssetID(asset->id, asset->path));
        return found;
    }

    UnkResKey name(asset->id, asset->path);
    if (CRntString_FindLastChar(&PathString(asset->path), '/', -1) >= 0) {
        Take(found, AssetID(asset->id, CFilePathStrId()));
    } else {
        if (table)
            Take(found, Search(table, name, &g_empty_file_path_id));
        for (TableList::Iterator it = self->tables.begin(); !IsComplete_l0ea448(found) && it != self->tables.end(); ++it)
            Take(found, Search(*it, name, &g_empty_file_path_id));
        if (!IsComplete_l0ea448(found))
            Take(found, Search(&self->own_table, name, table ? &table->base_path : &g_empty_file_path_id));
    }
    return found;
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
