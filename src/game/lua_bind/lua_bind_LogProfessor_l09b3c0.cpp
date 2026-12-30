// lua_bind's unit (tools/tu_map.py): a script binding that logs a "professor encounter" message to the
// game manager's message log, with its list of names turned into string ids as the message's arguments.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lua.h"
#include "base/UnkDestructors.h"
#include "base/file/nx/UnkStrList_l02e468.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkMlogBlock_7100456b7c.h"
#include "game/UnkStrList_7101a1a070.h"
#include "game/UnkTU2677.h"
#include "types.h"

using base::global::CStrId;

// The game manager's view holding the message log's callbacks.
struct UnkGameManagerMlog_l09b3c0 {
    u8 pad_0x0[0x2128];
    u8 field_0x2128[1];
};

namespace {

static inline UnkMlogBlock_7100456b7c MlogMessage(CStrId text) { return UnkMlogBlock_7100456b7c(1, text); }

}  // namespace

int fn_710109b3c0(lua_State* L) {
    UnkStrList_7101a1a070 names;
    if (fn_71010c0270(L, "S", &names)) {
        UnkMlogBlock_7100456b7c message = MlogMessage(CStrId("#MLOG_PROFESSOR_ENCOUNTER", true));
        for (UnkStrNode_l02e468* node = names.head; node; node = node->next) {
            const char* text = node->str.data;
            CStrId id(text ? text : g_empty_text, true);
            message.ids.EmplaceBack(reinterpret_cast<base::UnkStrIdMember&&>(id));
        }
        fn_7100456b7c(reinterpret_cast<UnkGameManagerMlog_l09b3c0*>(g_unk_7101d47310)->field_0x2128,
                      reinterpret_cast<const UnkMlogMessage_b42a1*>(&message));
    }
    return 0;
}
