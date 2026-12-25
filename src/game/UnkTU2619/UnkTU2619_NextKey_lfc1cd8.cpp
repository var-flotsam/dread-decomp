// Unit 2619 (a Lua table walker): steps the walk to the next key of the table at `index` that is neither the
// skipped id nor one of the keys already passed, and makes it the current key.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lua.h"
#include "../../../lib/lua/lauxlib.h"
#include "base/UnkCloneRecords.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

struct UnkLuaWalker_b0253 {
    lua_State* L;  // 0x0
    s32 base_index;  // 0x8
    u8 pad_0xc[0x4];
    s32 depth;  // 0x10
    u8 pad_0x14[0x4];
    CStrId key;  // 0x18
    s32 level;  // 0x20
    u8 pending;  // 0x24
    u8 pad_0x25[0x3];
    base::UnkStrIdVec keys;  // 0x28

    // The stack index the cursor is at: the top while it is inside a table, else the base.
    s32 Top() {
        if (depth >= 1)
            return lua_gettop(L);
        return base_index;
    }
    // One below that, for the entry the walk steps back to.
    s32 Below() {
        if (depth >= 1)
            return lua_gettop(L) - 1;
        return base_index;
    }
};
static_assert(__builtin_offsetof(UnkLuaWalker_b0253, keys) == 0x28, "UnkLuaWalker_b0253 layout");

// The id of the keys the walk skips.
extern CStrId g_unk_71729eff28;

// The string on the script stack at `index`, as an id; empty when it is no string.
static inline void ReadKey(CStrId* id, lua_State* L, s32 index) {
    if (lua_isstring(L, index)) {
        // Built as the base id, which releases nothing: `id` takes over its reference.
        base::global::StrIdBase text(luaL_checklstring(L, index, nullptr), true);
        id->Reset();
        id->data = text.data;
    }
}

// The first of the ids equal to `id`, or the end of the array when none is.
static inline CStrId* Find(const base::UnkStrIdVec& ids, const CStrId& id) {
    for (u32 i = 0; i < ids.count; ++i) {
        if (ids.data[i].data == id.data)
            return &ids.data[i];
    }
    return &ids.data[ids.count];
}

bool fn_7100fc1cd8(UnkLuaWalker_b0253* self, s32 index) {
    if (lua_type(self->L, index) != LUA_TTABLE)
        return false;
    while (lua_next(self->L, index)) {
        s32 type = lua_type(self->L, -2);
        if (type != LUA_TSTRING)
            return true;
        {
            CStrId id;
            ReadKey(&id, self->L, -2);
            if (id.data != g_unk_71729eff28.data && Find(self->keys, id) == &self->keys.data[self->keys.count]) {
                self->key = id;
                return true;
            }
        }
        lua_settop(self->L, -2);
    }
    return false;
}
