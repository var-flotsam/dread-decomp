// lua_bind's unit (tools/tu_map.py): a script binding that turns its list of names into string ids
// and removes every section of the game blackboard not named there (fn_7101048034).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lua.h"
#include "base/file/nx/UnkStrList_l02e468.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkStrList_7101a1a070.h"
#include "game/UnkTU2677.h"
#include "game/UnkIdList_7101aa9ae0.h"
#include "types.h"

using base::global::CStrId;

struct UnkStrIdList_l048034;
void fn_7101048034(CBlackboard* self, const UnkStrIdList_l048034* keep);

int fn_7101075230(lua_State* L) {
    UnkStrList_7101a1a070 names;
    if (fn_71010c0270(L, "S", &names)) {
        CBlackboard* board = &g_unk_7101d47310->field_0x968;
        UnkIdList_7101aa9ae0 ids;
        for (UnkStrNode_l02e468* node = names.head; node; node = node->next)
            ids.PushBack(CStrId(node->str, true));
        fn_7101048034(board, reinterpret_cast<const UnkStrIdList_l048034*>(&ids));
    }
    return 0;
}
