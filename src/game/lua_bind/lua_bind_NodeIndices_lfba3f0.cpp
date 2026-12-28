// lua_bind's unit (tools/tu_map.py): a script binding that finds an entity's door-like logic object
// (fn_710055b104), looks a list of names up as world graph nodes and hands their indices, with a number,
// to the object the second argument names (fn_71006f9c98).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lua.h"
#include "base/file/nx/CDeviceNX.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2677.h"
#include "base/UnkVtableList.h"
#include "types.h"
#include "game/UnkTU811.h"
#include "game/UnkLuaStrData.h"
#include "game/UnkLuaDoorTarget.h"
#include "game/CWorldGraph.h"

using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;
using base::global::StringPoolEntry;
using base::global::StringPool;

void fn_71006f9c98(UnkLuaDoorObj* self, s32 value, CRntVector<s32>* indices);

static inline void* FindObject(UnkGameManager* manager, const CStrId& id, u32 flags_value) {
    u64 hash;
    alignas(8) u32 flags;
    u32 k = flags_value;
    u64 h = reinterpret_cast<UnkLuaStrData*>(id.data)->hash;
    hash = h;
    flags = k;
    return fn_7100deba8c(manager, &hash, &flags);
}

// A node of the argument reader's string list: a string and the next node.
struct UnkLuaNameNode_lfba3f0 {
    CRntString text;
    UnkLuaNameNode_lfba3f0* next;  // 0x30
};

// A list of strings filled by the argument reader's "S".
struct UnkLuaNameList_lfba3f0 : base::UnkVtableList<UnkLuaNameNode_lfba3f0> {
    UnkLuaNameList_lfba3f0() {
        vtable = g_unk_7101a1a070 + 2;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkLuaNameList_lfba3f0() {
        vtable = g_unk_7101a1a070 + 2;
        ClearDestroying();
    }
};

// A name read from the list as a string id (fn_7100000850); released in one step.
struct UnkNameId_lfba3f0 {
    StringPoolEntry* data;

    explicit UnkNameId_lfba3f0(const CRntString& str) {
        CStrId_ConstructFromRntString(reinterpret_cast<base::global::StrIdBase*>(this), str, true);
    }
    ~UnkNameId_lfba3f0() {
        if (StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                if (--data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

int fn_7100fba3f0(lua_State* L) {
    const char* name;
    const char* object_name;
    UnkLuaNameList_lfba3f0 names;
    s32 value;
    if (!fn_71010c0270(L, "ssSi", &name, &object_name, &names, &value) || !*name || !*object_name ||
        names.count == 0)
        return 0;
    void* object;
    {
        UnkGameManager* manager = g_unk_7101d47310;
        CStrId id(name, true);
        object = FindObject(manager, id, g_unk_71727bebb8);
    }
    if (!object)
        return 0;
    UnkLuaDoorTarget* target = fn_710055b104(object);
    if (!target)
        return 0;
    CStrId id(object_name, true);
    u64 count = target->count;
    u64 index = count;
    for (u64 i = 0; i != count; ++i) {
        if (target->ids[i] == id) {
            index = i;
            break;
        }
    }
    UnkLuaDoorObj* door = &target->objects[index];
    CRntVector<s32> indices(0xf);
    for (UnkLuaNameNode_lfba3f0* node = names.head; node; node = node->next) {
        UnkNameId_lfba3f0 node_id(node->text);
        s32 node_index =
            CWorldGraph_FindNodeIndexById(reinterpret_cast<UnkWorldGraphEntries_b47a3*>(target),
                                          reinterpret_cast<const u64*>(&node_id));
        if (node_index != -1)
            indices.PushBackCopy(node_index);
    }
    if (indices.count != 0) {
        CRntVector<s32> copy(indices);
        fn_71006f9c98(door, value, &copy);
        copy.Free();
    }
    indices.Free();
    return 0;
}
