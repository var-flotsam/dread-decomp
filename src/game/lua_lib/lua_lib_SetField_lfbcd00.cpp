// Unit 2617 (tools/tu_map.py, "lua_lib"): a game object's __newindex, which sets the reflected field the
// key names to the value at the top of the Lua stack. Names and layouts are placeholders.
#include <string.h>
#include "../../../lib/lua/lauxlib.h"
#include "../../../lib/lua/lua.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkTU2676.h"
#include "game/UnkTU85.h"
#include "game/lua_lib.h"
#include "types.h"

using base::reflection::CClass;
using base::reflection::CVariable;
using base::reflection::UnkReflValue;

bool fn_7101043a04(UnkCameraCtrl* controller, const char* name, lua_State* L, s32 mode);
UnkReflValue fn_7100fbdfd0(lua_State* L, s32 index);

// The userdata's referent: the game object, null once deleted.
struct UnkGameObjectRef_lfbcd00 {
    u8 pad_0x0[0x10];
    UnkCameraCtrl* object;  // 0x10
};

// A typed pointer: an object with its type.
struct UnkTyped_lfbcd00 {
    const void* type;
    void* ptr;
};

// Where a reflected value's data is: inline when small, else behind its pointer.
static inline void* ValueAddress_lfbcd00(UnkReflValue& value) {
    if (value.by_reference == 1 || value.type->m_size > 8)
        return value.data;
    return &value;
}

// The class's field with that name hash, null when there is none.
static inline CVariable* FindField_lfbcd00(CClass* cls, u64 key) {
    CVariable* it = cls->m_fields.Find(key);
    return it != cls->m_fields.End() ? it : nullptr;
}

int fn_7100fbcd00(lua_State* L) {
    if (lua_type(L, 1) != LUA_TUSERDATA)
        return 0;
    UnkGameObjectRef_lfbcd00** ud =
        static_cast<UnkGameObjectRef_lfbcd00**>(fn_71010a4740(L, 1, "__GameObjectType"));
    if (!ud) {
        luaL_typerror(L, 1, "__GameObjectType");
        return 0;
    }
    UnkCameraCtrl* object;
    if (!*ud || !(object = (*ud)->object)) {
        luaL_error(L, "GameObject has been deleted!");
        return 0;
    }
    const char* name = luaL_checklstring(L, 2, nullptr);
    if (fn_7101043a04(object, name, L, 3))
        return 0;

    char* type = fn_710009dcd8(reinterpret_cast<char*>(const_cast<CClass*>(object->vf_0x0())), object);
    UnkTyped_lfbcd00 obj = {type, object};
    UnkReflValue value = fn_7100fbdfd0(L, -1);
    UnkTyped_lfbcd00 typed = {value.type, value.type ? ValueAddress_lfbcd00(value) : nullptr};
    u64 key = StringCrc64(name, strlen(name));
    base::reflection::UnkTypedRef ref;
    fn_71000a174c(&ref, &typed);

    CClass* cls = nullptr;
    if (type) {
        auto* reflected = reinterpret_cast<base::reflection::ReflectedObject*>(type);
        cls = fn_710009d50c(reflected->refl_GetDynamicClass(), fn_7100096100()) ? reinterpret_cast<CClass*>(type)
                                                                                  : nullptr;
    }
    if (CVariable* field = FindField_lfbcd00(cls, key))
        SetReflectedFieldValue(reinterpret_cast<UnkReflField*>(field), reinterpret_cast<const UnkReflFieldObject*>(&obj),
                               reinterpret_cast<UnkReflValueArg*>(&ref));
    fn_71000a1c60(&value);
    return 0;
}
