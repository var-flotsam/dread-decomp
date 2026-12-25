// lua_bind's unit (tools/tu_map.py): a script binding that logs a "professor encounter" message to the
// game manager's message log, with its list of names turned into string ids as the message's arguments.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lua.h"
#include "base/UnkDestructors.h"
#include "base/UnkVtableList.h"
#include "base/file/nx/CDeviceNX.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2677.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

// The game manager's view holding the message log's callbacks.
struct UnkGameManagerMlog_l09b3c0 {
    u8 pad_0x0[0x2128];
    u8 field_0x2128[1];
};

namespace {

// A node of the argument reader's string list: a string and the next node.
struct UnkLuaNameNode_l09b3c0 {
    CRntString text;
    UnkLuaNameNode_l09b3c0* next;  // 0x30
};

// A list of strings filled by the argument reader's "S".
struct UnkLuaNameList_l09b3c0 : base::UnkVtableList<UnkLuaNameNode_l09b3c0> {
    UnkLuaNameList_l09b3c0() {
        vtable = g_unk_7101a1a070 + 2;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkLuaNameList_l09b3c0() {
        vtable = g_unk_7101a1a070 + 2;
        ClearDestroying();
    }
};

// A message-log entry: its kind, its text id and the ids of its arguments.
struct UnkMlogMessage_l09b3c0 {
    u32 kind;
    CStrId text;
    base::global::CRntVector<base::UnkStrIdMember> args;

    UnkMlogMessage_l09b3c0(u32 k, const CStrId& t) : kind(k), text(t), args(0xc) {}
    ~UnkMlogMessage_l09b3c0() { args.Free(); }
};

static inline UnkMlogMessage_l09b3c0 MlogMessage(CStrId text) { return UnkMlogMessage_l09b3c0(1, text); }

}  // namespace

int fn_710109b3c0(lua_State* L) {
    UnkLuaNameList_l09b3c0 names;
    if (fn_71010c0270(L, "S", &names)) {
        UnkMlogMessage_l09b3c0 message = MlogMessage(CStrId("#MLOG_PROFESSOR_ENCOUNTER", true));
        for (UnkLuaNameNode_l09b3c0* node = names.head; node; node = node->next) {
            const char* text = node->text.data;
            CStrId id(text ? text : g_empty_text, true);
            message.args.EmplaceBack(reinterpret_cast<base::UnkStrIdMember&&>(id));
        }
        fn_7100456b7c(reinterpret_cast<UnkGameManagerMlog_l09b3c0*>(g_unk_7101d47310)->field_0x2128,
                      reinterpret_cast<const UnkMlogMessage_b42a1*>(&message));
    }
    return 0;
}
