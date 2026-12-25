// Unit 2618 ("lua_lib"): the typed-value reader's enum case: the Lua argument at the reader's index is
// read as a string id and the enumerator of that name is stored in the value. Returns whether the
// argument was a string.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lauxlib.h"
#include "../../../lib/lua/lua.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/CEnumType.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "types.h"

using base::global::CStrId;
using base::global::StrIdBase;
using base::reflection::CEnumType;
using base::reflection::CType;
using base::reflection::ReflectedObject;

struct UnkLuaArgReader_lfbff50 {
    u8 pad_0x0[0x10];
    lua_State* L;
    int index;
};

// A reflected value: the value's storage at +0x8.
struct UnkEnumValueRef {
    void* field_0x0;
    s32* value;
};

void fn_710009996c(const CEnumType* self, const UnkEnumValueRef* out, const CStrId* name);

// The string argument at `index` as an id, replacing `out`'s.
static inline bool ReadArg(lua_State* L, CStrId* out, int index) {
    if (!lua_isstring(L, index))
        return false;
    // Built as the base id, which releases nothing: `out` takes over its reference.
    StrIdBase text(luaL_checkstring(L, index), true);
    out->Reset();
    out->data = text.data;
    return true;
}

// The value's type as an enum type, or null when it is not one.
static inline const CEnumType* AsEnumType(void* type) {
    if (!type)
        return nullptr;
    const CType* cls = reinterpret_cast<const CType*>(static_cast<ReflectedObject*>(type)->refl_GetDynamicClass());
    return fn_710009d50c(cls, fn_710009921c()) ? static_cast<const CEnumType*>(type) : nullptr;
}

// The enumerator named by the string argument at `index`, stored in the value.
static inline bool ReadArg(lua_State* L, UnkEnumValueRef* value, int index) {
    CStrId name;
    if (!ReadArg(L, &name, index))
        return false;
    fn_710009996c(AsEnumType(value->field_0x0), value, &name);
    return true;
}

bool fn_7100fbff50(UnkLuaArgReader_lfbff50* reader, UnkEnumValueRef* value) {
    return ReadArg(reader->L, value, reader->index);
}
