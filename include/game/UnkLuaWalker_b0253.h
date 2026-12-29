#pragma once

// The walker over nested Lua tables (units 2619 and 2620).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../lib/lua/lua.h"
#include "base/UnkCloneRecords.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkLuaWalker_b0253 {
    lua_State* L;    // 0x0
    s32 base_index;  // 0x8
    u8 pad_0xc[0x4];
    s32 depth;  // 0x10
    u8 pad_0x14[0x4];
    base::global::CStrId key;  // 0x18
    s32 level;                 // 0x20
    u8 pending;                // 0x24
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
