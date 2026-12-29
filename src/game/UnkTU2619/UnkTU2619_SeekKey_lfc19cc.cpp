// Unit 2619 (a Lua table walker): moves the walk to the entry of the current table whose string key is `key`,
// makes it the current key and records it as passed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lua.h"
#include "../../../lib/lua/lauxlib.h"
#include "base/global/CStrId.h"
#include "game/UnkLuaWalker_b0253.h"
#include "types.h"

using base::global::CStrId;

// The string on the script stack at `index`, as an id; empty when it is no string.
static inline void ReadKey(CStrId* id, lua_State* L, s32 index) {
    if (lua_isstring(L, index)) {
        // Built as the base id, which releases nothing: `id` takes over its reference.
        base::global::StrIdBase text(luaL_checklstring(L, index, nullptr), true);
        id->Reset();
        id->data = text.data;
    }
}

bool fn_7100fc19cc(UnkLuaWalker_b0253* self, const CStrId& key) {
    bool found = self->key.data == key.data;
    if (!found) {
        if (self->keys.count != 0) {
            s32 below = lua_gettop(self->L) - 2;
            lua_type(self->L, below);
            lua_settop(self->L, -3);
        }
        s32 index = self->Top();
        if (lua_type(self->L, index) == LUA_TTABLE) {
            lua_pushnil(self->L);
            while (lua_next(self->L, index)) {
                if (lua_type(self->L, -2) == LUA_TSTRING) {
                    CStrId id;
                    ReadKey(&id, self->L, -2);
                    if (id.data == key.data) {
                        self->key = id;
                        self->pending = 1;
                        self->keys.PushBack(key);
                        found = true;
                    }
                }
                if (found)
                    break;
                lua_settop(self->L, -2);
            }
        }
    }
    return found;
}
