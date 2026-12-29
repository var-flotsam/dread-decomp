// lua_bind's unit: a script binding that turns its list of names into string ids and removes every
// section of the game manager's second blackboard (the archive flags) not named there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lua.h"
#include "base/UnkVtableList.h"
#include "base/file/nx/CDeviceNX.h"
#include "base/file/nx/UnkStrList_l02e468.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkIdList_7101aa9ae0.h"
#include "game/UnkTU2677.h"
#include "types.h"

using base::global::CStrId;

struct UnkStrIdList_l048034;
void fn_7101048034(CBlackboard* self, const UnkStrIdList_l048034* keep);

// A list of strings filled by the argument reader's "S".
struct UnkLuaNameList_l09fc60 : base::UnkVtableList<UnkStrNode_l02e468> {
    UnkLuaNameList_l09fc60() {
        vtable = g_unk_7101a1a070 + 2;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkLuaNameList_l09fc60() {
        vtable = g_unk_7101a1a070 + 2;
        ClearDestroying();
    }
};

int fn_710109fc60(lua_State* L) {
    UnkLuaNameList_l09fc60 names;
    if (fn_71010c0270(L, "S", &names)) {
        UnkIdList_7101aa9ae0 ids;
        UnkStrNode_l02e468* node = names.head;
        while (node) {
            ids.PushBack(CStrId(node->str, true));
            node = node->next;
        }
        fn_7101048034(&g_unk_7101d47310->field_0x820, reinterpret_cast<const UnkStrIdList_l048034*>(&ids));
    }
    return 0;
}
