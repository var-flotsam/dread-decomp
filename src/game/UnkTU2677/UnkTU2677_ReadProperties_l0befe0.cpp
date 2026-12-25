// Unit 2677: copies the key/value pairs of a Lua table into a property bag (numbers as
// floats or integers, strings, booleans).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lauxlib.h"
#include "../../../lib/lua/lua.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/PropertyBag.h"
#include "game/UnkTU2676.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

// A string with 0x100 bytes of inline storage (0x148 bytes).
struct UnkInlineString_l0befe0 {
    u8 str[0x30];
    char* storage_vtable;  // +0x30
    u8 buffer[0x100];
    u64 field_0x138;
    u32 field_0x140;

    CRntString* Str() { return reinterpret_cast<CRntString*>(str); }
    explicit UnkInlineString_l0befe0(const char* text) {
        CRntString_InitWithAllocator(Str(), reinterpret_cast<base::IAllocator*>(&storage_vtable));
        field_0x138 = 0;
        storage_vtable = reinterpret_cast<char*>(g_inline_string_256_allocator_vtable + 2);
        field_0x140 = 0;
        CRntString_AssignCString(Str(), text);
    }
    ~UnkInlineString_l0befe0() {
        CRntString_Clear(Str());
        CRntString_Destroy(Str());
    }
};

s32 fn_71010befe0(lua_State* L, void* out, s32 idx) {
    PropertyBag* bag = static_cast<PropertyBag*>(out);
    if (lua_type(L, idx) != LUA_TTABLE)
        return 1;

    s32 ok = 1;
    lua_pushvalue(L, idx);
    lua_pushnil(L);
    while (lua_next(L, -2)) {
        const char* name = luaL_checklstring(L, -2, nullptr);
        CStrId key(name, true);
        if (lua_isnumber(L, -1)) {
            UnkInlineString_l0befe0 text(lua_tolstring(L, -1, nullptr));
            // A number with a decimal point, or under a key starting with 'f', is a float.
            bool has_point = CRntString_Contains(text.Str(), ".");
            bool float_name = name[0] == 'f';
            if (has_point | float_name)
                fn_710033187c(bag, key, luaL_checknumber(L, -1));
            else
                fn_7100aa3b9c(bag, key, luaL_checkinteger(L, -1));
        } else if (lua_isstring(L, -1)) {
            fn_710050e4dc(bag, key, luaL_checklstring(L, -1, nullptr));
        } else if (lua_type(L, -1) == LUA_TBOOLEAN) {
            fn_710050f4ac(bag, key, fn_71010a4900(L, -1) != 0);
        } else {
            ok = 0;
        }
        lua_pop(L, 1);
    }
    lua_pop(L, 1);
    return ok;
}
