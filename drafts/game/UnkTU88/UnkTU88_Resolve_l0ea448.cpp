// Resource registry (unit 88): the full key a key names. A path the file registry already knows is kept;
// a path with a directory keeps only its type; a bare name is looked up in the caller's path table, then in
// the registry's list of tables and then in its own.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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
AssetID fn_710001b870(UnkPathTable_l0173e0* table, const AssetID* key, const CFilePathStrId* fallback);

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

struct RegistryView {
    u8 pad_0x0[0x118];
    AssetPathTable own_table;  // 0x118
    u8 pad_0x148[0x10];
    TableList tables;  // 0x158
};
static_assert(__builtin_offsetof(RegistryView, tables) == 0x158, "registry layout");

// Moves a key into another: each id releases its old string, then takes the other's.
inline void Take(UnkResKey& to, CStrId& type, CFilePathStrId& path) {
    to.type.ReleaseAndTake(type);
    reinterpret_cast<CFilePathStrId&>(to.path) = static_cast<CFilePathStrId&&>(path);
}
inline void Take(UnkResKey& to, AssetID&& from) { Take(to, from.id, from.path); }
inline void Take(UnkResKey& to, UnkResKey&& from) {
    Take(to, from.type, reinterpret_cast<CFilePathStrId&>(from.path));
}

inline AssetID Search(AssetPathTable* table, const AssetID& name, const CFilePathStrId* base_path) {
    return fn_710001b870(reinterpret_cast<UnkPathTable_l0173e0*>(table), &name, base_path);
}

// The path's text, counting the read.
inline const CRntString& PathString(const CFilePathStrId& path) {
    ++path.data->reads;
    return path.data->String();
}

}  // namespace

UnkResKey fn_71000ea448(UnkResRegistry* registry, const UnkResKey* key, void* a) {
    RegistryView* self = reinterpret_cast<RegistryView*>(registry);
    const AssetID* asset = reinterpret_cast<const AssetID*>(key);
    AssetPathTable* table = static_cast<AssetPathTable*>(a);
    UnkResKey result(g_empty_str_id, g_empty_file_path_id);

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
        Take(result, UnkResKey(key->type, asset->path));
        return result;
    }

    UnkResKey sought(key->type, asset->path);
    const AssetID& name = reinterpret_cast<const AssetID&>(sought);
    if (CRntString_FindLastChar(&PathString(asset->path), '/', -1) >= 0) {
        Take(result, UnkResKey(key->type, CFilePathStrId()));
    } else {
        if (table)
            Take(result, Search(table, name, &g_empty_file_path_id));
        for (TableList::Iterator it = self->tables.begin();
             (result.type.data == &g_string_pool->empty || result.path.data == &g_file_path_pool->empty) &&
             it != self->tables.end();
             ++it)
            Take(result, Search(*it, name, &g_empty_file_path_id));
        if (result.type.data == &g_string_pool->empty || result.path.data == &g_file_path_pool->empty)
            Take(result, Search(&self->own_table, name, table ? &table->base_path : &g_empty_file_path_id));
    }
    return result;
}
