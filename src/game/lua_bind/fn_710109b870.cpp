// Unit 2667 (lua_bind): the display object a script argument names: a "__DisplayObjectType"
// userdata's weak handle target, or a path looked up in the GUI root.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lauxlib.h"
#include "../../../lib/lua/lua.h"
#include "base/global/CRntString.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU2744.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CRntString;

// CLEANUP(steering): barrier: keeps the return of the userdata's target apart from the function's other return
UnkGuiDisplayObject* fn_710109b870(lua_State* L, int index) {
    UnkGuiDisplayObject* object = nullptr;
    int type = lua_type(L, index);
    if (type == LUA_TSTRING) {
        const char* path = luaL_checkstring(L, index);
        UnkGuiRoot* root = g_unk_717271e8f8;
        CRntString name(path);
        object = CGUIManager_FindDisplayObjectByPath(root, reinterpret_cast<const char* const*>(&name));
    } else if (type == LUA_TUSERDATA) {
        WeakHandle** ud = static_cast<WeakHandle**>(luaL_checkudata(L, index, "__DisplayObjectType"));
        if (ud != nullptr && *ud != nullptr) {
            UnkGuiDisplayObject* target = reinterpret_cast<UnkGuiDisplayObject*>((*ud)->target);
            // Keeps this return apart from the one at the end.
            asm("" : "+r"(target));
            return target;
        }
    }
    return object;
}