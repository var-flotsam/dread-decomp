// Unit 2666 (lua bindings): takes a string id from the top of the Lua stack, reads a second name
// with the "s_" format and asks the resource manager about the pair, pushing the answer as a bool.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lua.h"
#include "../../../lib/lua/lauxlib.h"
#include "base/global/CStrId.h"
#include "game/UnkTU2677.h"
#include "game/UnkTU426.h"
#include "types.h"

using base::global::CStrId;

int fn_71010786f0(lua_State* L) {
    const char* name;
    CStrId id;
    bool result = false;
    if (lua_isstring(L, -1)) {
        {
            // Built as the base id, which releases nothing: `id` takes over its reference.
            base::global::StrIdBase text(luaL_checklstring(L, -1, nullptr), true);
            id.Reset();
            id.data = text.data;
        }
        if (fn_71010c0270(L, "s_", &name)) {
            UnkResourceManager* manager = g_unk_71726ae8a8;
            CStrId other(name, true);
            result = fn_71002f70b0(manager, &other, &id);
        }
    }
    return fn_71010c0b40(L, "b", result);
}
