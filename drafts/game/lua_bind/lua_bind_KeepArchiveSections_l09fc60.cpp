// lua_bind's unit: a script binding that turns its list of names into string ids and removes every
// section of the game manager's second blackboard (the archive flags) not named there.
// Names and layouts are placeholders.
#include "../../../lib/lua/lua.h"
#include "base/file/nx/CDeviceNX.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/CGameManager/CTunableGameManager.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2677.h"
#include "base/UnkVtableList.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkStrIdList_l048034;
void fn_7101048034(CBlackboard* self, const UnkStrIdList_l048034* keep);

// A node of the argument reader's string list: a string and the next node.
struct UnkLuaNameNode_l075230 {
    CRntString text;
    UnkLuaNameNode_l075230* next;  // 0x30
};

// A list of strings filled by the argument reader's "S".
struct UnkLuaNameList_l075230 : base::UnkVtableList<UnkLuaNameNode_l075230> {
    UnkLuaNameList_l075230() {
        vtable = g_unk_7101a1a070 + 2;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkLuaNameList_l075230() {
        vtable = g_unk_7101a1a070 + 2;
        ClearDestroying();
    }
};

struct UnkLuaIdNode_l075230 {
    CStrId id;
    UnkLuaIdNode_l075230* next;
};

// A local list of string ids; destroying it releases the ids and frees the nodes.
struct UnkLuaIdList_l075230 : base::UnkVtableList<UnkLuaIdNode_l075230> {
    UnkLuaIdList_l075230() {
        vtable = g_unk_7101aa9ae0 + 2;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkLuaIdList_l075230() {
        vtable = g_unk_7101aa9ae0 + 2;
        for (UnkLuaIdNode_l075230* node = head; node;) {
            UnkLuaIdNode_l075230* next = node->next;
            node->id.Reset();
            allocator->Free(node);
            node = next;
        }
    }

    // Appends a node taking the id.
    void PushBack(CStrId&& id) {
        UnkLuaIdNode_l075230* node =
            static_cast<UnkLuaIdNode_l075230*>(allocator->Allocate(sizeof(UnkLuaIdNode_l075230), 8, flags));
        if (!node)
            return;
        node->id.data = id.data;
        id.data = &g_string_pool->empty;
        node->next = nullptr;
        UnkLinkedList::PushBack(node);
    }
};

// Appends an id for each name of the list.
inline void AppendIds(UnkLuaIdList_l075230& ids, const UnkLuaNameList_l075230& names) {
    for (UnkLuaNameNode_l075230* node = names.head; node; node = node->next)
        ids.PushBack(CStrId(node->text, true));
}

int fn_710109fc60(lua_State* L) {
    UnkLuaNameList_l075230 names;
    if (fn_71010c0270(L, "S", &names)) {
        UnkLuaIdList_l075230 ids;
        AppendIds(ids, names);
        fn_7101048034(&g_unk_7101d47310->field_0x820, reinterpret_cast<const UnkStrIdList_l048034*>(&ids));
    }
    return 0;
}
