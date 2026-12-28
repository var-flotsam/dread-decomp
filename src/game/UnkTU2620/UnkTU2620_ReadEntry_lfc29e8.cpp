// Unit 2620 (tools/tu_map.py): steps the script reader to the named entry and reads it into a typed value:
// a plain value, the type name a table carries in its "__Type" field, or the number of entries of a table
// (string keys equal to one reserved id not counted).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lua.h"
#include "../../../lib/lua/lauxlib.h"
#include "base/UnkCloneRecords.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/ReflectedAttributes.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CType;
using base::reflection::UnkTypedRef;

// A typed pointer to a value the reader fills (a CName id here).
struct UnkReadArg_b0249 {
    const base::reflection::CType* type;
    u64* value;
};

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

bool fn_7100fc18bc(UnkLuaWalker_b0253* self, s32 level, const CStrId& key);
bool fn_7100fbded0(lua_State* L, UnkReadArg_b0249* arg, s32 index);
const base::reflection::CType* fn_7100fbdf20(lua_State* L, int index);

// The id of the keys the walk skips.
extern CStrId g_unk_71729eff28;

// Stores `src` (of type `type`) into the value the argument points to.
template <class T>
static inline void Store(UnkReadArg_b0249* arg, T* src) {
    const CType* type = arg->type;
    UnkTypedRef ref = {base::reflection::ValueType<T>(), src};
    fn_710009d7a8(type, reinterpret_cast<UnkTypedRef*>(arg), &ref);
}

// The string on the script stack at `index`, as an id; empty when it is no string.
static inline void ReadKey(CStrId* id, lua_State* L, s32 index) {
    if (lua_isstring(L, index)) {
        // Built as the base id, which releases nothing: `id` takes over its reference.
        base::global::StrIdBase text(luaL_checklstring(L, index, nullptr), true);
        id->Reset();
        id->data = text.data;
    }
}

bool fn_7100fc29e8(void* reader, u32 flags, UnkReadArg_b0249* arg, const CStrId* name) {
    auto* self = static_cast<UnkLuaWalker_b0253*>(reader);
    if (!fn_7100fc18bc(self, flags, *name))
        return false;

    switch (self->level) {
    case 0:
        if (self->depth <= 0) {
            Store(arg, &g_empty_str_id);
            return true;
        }
        fn_7100fbded0(self->L, arg, -2);
        return false;

    case 1: {
        if (self->depth >= 1) {
            s32 index = lua_gettop(self->L);
            lua_type(self->L, index);
            lua_getfield(self->L, index, "__Type");
            bool found = false;
            if (lua_type(self->L, -1) == LUA_TSTRING) {
                fn_7100fbded0(self->L, arg, -1);
                found = true;
            }
            lua_settop(self->L, -2);
            return found;
        }
        const CType* type = fn_7100fbdf20(self->L, -1);
        Store(arg, const_cast<CStrId*>(&type->sName));
        return false;
    }

    case 2: {
        s32 index = self->Top();
        if (lua_type(self->L, index) != LUA_TTABLE)
            return fn_7100fbded0(self->L, arg, index);
        u32 count = 0;
        lua_pushnil(self->L);
        while (lua_next(self->L, index)) {
            bool skipped = false;
            if (lua_type(self->L, -2) == LUA_TSTRING) {
                CStrId id;
                ReadKey(&id, self->L, -2);
                skipped = id.data == g_unk_71729eff28.data;
            }
            if (!skipped)
                ++count;
            lua_settop(self->L, -2);
        }
        Store(arg, &count);
        return true;
    }
    }
    return false;
}
