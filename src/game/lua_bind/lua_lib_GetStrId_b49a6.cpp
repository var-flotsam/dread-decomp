// Unit 2618 (tools/tu_map.py, "lua_lib"): the string-id argument reader (beside the integer readers of
// src/game/lua_bind/lua_lib_GetInteger_b48a3.cpp): when the argument at the reader's index is a string,
// it is read (luaL_checklstring) and interned as an id (fn_71000003d4) that replaces `out`'s, the old id
// released.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lua.h"
#include "../../../lib/lua/lauxlib.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::StrIdBase;
using base::global::StringPool;

struct UnkLuaArgReader_b49a6 {
    u8 pad_0x0[0x10];
    lua_State* L;
    int index;
};

bool fn_7100fbfd20(UnkLuaArgReader_b49a6* reader, StrIdBase* out) {
    lua_State* L = reader->L;
    int index = reader->index;
    if (!lua_isstring(L, index))
        return false;
    StrIdBase id(luaL_checkstring(L, index), true);
    if (StringPool* pool = g_string_pool) {
        if (out->data && out->data != &pool->empty) {
            --out->data->ref_count;
            if (out->data->ref_count == 0) {
                StringPool_Release(pool, out->data);
                pool = g_string_pool;
            }
        }
        out->data = &pool->empty;
    }
    out->data = id.data;
    return true;
}
