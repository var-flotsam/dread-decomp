// Unit 2618 ("lua_lib"): the reflected type of the Lua value at a stack index (void for nil, bool,
// float, string, or CVector3D for a userdata of that name; null otherwise).
// Inferred names, layouts and comments are unchecked unless marked.
#include "../../../lib/lua/lua.h"
#include "base/reflection/CType.h"
#include "game/UnkTU2676.h"
#include "types.h"

extern base::reflection::CType g_type_void;

const base::reflection::CType& fn_710000d228();
const base::reflection::CType& fn_710000abbc();
const base::reflection::CType& fn_7100007f84();
const base::reflection::CType& fn_71000246e4();

const base::reflection::CType* fn_7100fbdf20(lua_State* L, int index) {
    const base::reflection::CType* type = nullptr;
    switch (lua_type(L, index)) {
    case LUA_TNIL:
        type = &g_type_void;
        break;
    case LUA_TBOOLEAN:
        type = &fn_710000d228();
        break;
    case LUA_TNUMBER:
        type = &fn_710000abbc();
        break;
    case LUA_TSTRING:
        type = &fn_7100007f84();
        break;
    case LUA_TUSERDATA:
        if (fn_71010a4740(L, index, "base::math::CVector3D"))
            type = &fn_71000246e4();
        break;
    }
    return type;
}
