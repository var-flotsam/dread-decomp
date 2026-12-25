// Unit 2665 ("lua_lib"): __newindex of the scripts' display objects: hands the object the property the key names
// with the assigned boolean, number or string. A vector is read too, but the original never hands it over.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lauxlib.h"
#include "../../../lib/lua/lua.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/PropertyBag.h"
#include "game/UnkLuaDisplayObject_ovb0109.h"
#include "game/UnkTU2676.h"
#include "game/UnkTU2747.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::math::CVector3D;

struct UnkGooplotRecords_ovb0123;
void fn_7100595e28(UnkGooplotRecords_ovb0123* self, const u64* key, f32 value);

static inline UnkLuaDisplayObject_ovb0109* ToDisplayObject(lua_State* L, int index) {
    return static_cast<UnkLuaDisplayObject_ovb0109*>(fn_71010a4740(L, index, "__DisplayObjectType"));
}

// Writes a float under the id.
static inline void WriteFloat(PropertyBag* bag, const CStrId& id, f32 value) {
    u64 key = id.data->Key();
    fn_7100595e28(reinterpret_cast<UnkGooplotRecords_ovb0123*>(bag), &key, value);
}

// The vector the userdata holds, by value.
static inline CVector3D Copy(const CVector3D& v) {
    return v;
}

int fn_71010763e0(lua_State* L) {
    if (lua_type(L, 1) != LUA_TUSERDATA)
        return 0;
    UnkLuaDisplayObject_ovb0109* ud = ToDisplayObject(L, 1);
    if (!ud) {
        luaL_typerror(L, 1, "__DisplayObjectType");
        return 0;
    }
    UnkGuiDisplayObject* object = reinterpret_cast<UnkGuiDisplayObject*>(ud->Get());
    if (!object) {
        luaL_error(L, "DisplayObject has been deleted!");
        return 0;
    }
    CStrId name(luaL_checkstring(L, 2), true);
    switch (lua_type(L, 3)) {
    case LUA_TBOOLEAN: {
        bool value = fn_71010a4900(L, 3) != 0;
        PropertyBag bag;
        fn_710050f4ac(&bag, name, value);
        fn_71011cd424(object, &bag);
        break;
    }
    case LUA_TNUMBER: {
        PropertyBag bag;
        WriteFloat(&bag, name, luaL_checknumber(L, -1));
        fn_71011cd424(object, &bag);
        break;
    }
    case LUA_TSTRING: {
        CRntString value(luaL_checkstring(L, 3));
        PropertyBag bag;
        fn_710050e4dc(&bag, name, value.data ? value.data : g_empty_text);
        fn_71011cd424(object, &bag);
        break;
    }
    case LUA_TUSERDATA: {
        const CVector3D* vector = static_cast<const CVector3D*>(fn_71010a4740(L, 3, "base::math::CVector3D"));
        if (!vector)
            return luaL_error(L, "Invalid user type assignment");
        PropertyBag bag;
        const CVector3D value = Copy(*vector);
        fn_7101076a90(&bag, name, value);
        break;
    }
    default:
        return luaL_error(L, "Unknown type");
    }
    return 0;
}
