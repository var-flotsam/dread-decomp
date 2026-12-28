// Unit 2677: reads the Lua arguments a format string describes into the variables passed for them, one letter per
// argument: 'b', 'd', 'f', 'i', 'o', 's', 't' (a table, into a property bag), 'v', and 'B', 'F', 'I', 'S' for a
// table whose values are added to a list; '_' skips one and '|' marks the rest as optional.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include <stdarg.h>

#include "../../../lib/lua/lauxlib.h"
#include "../../../lib/lua/lua.h"
#include "base/UnkVtableList.h"
#include "base/global/CRntString.h"
#include "base/math/CVector.h"
#include "game/UnkTU2676.h"
#include "game/UnkTU57.h"
#include "game/lua_lib.h"
#include "types.h"

using base::global::CRntString;
using base::math::CVector3D;

s32 fn_71010befe0(lua_State* L, void* out, s32 idx);

struct UnkReadObject_l0c02f0 {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

template <class T>
struct UnkValueNode_l0c02f0 {
    T value;
    UnkValueNode_l0c02f0* next;

    explicit UnkValueNode_l0c02f0(const T& value) : value(value), next(nullptr) {}
};

// A list of the values read from a table.
template <class T>
struct UnkValueList_l0c02f0 : base::UnkVtableList<UnkValueNode_l0c02f0<T>> {
    using Node = UnkValueNode_l0c02f0<T>;

    void Add(const T& value) {
        void* memory = this->allocator->Allocate(sizeof(Node), 8, this->flags);
        if (memory)
            this->PushBack(new (memory) Node(value));
    }
};

// A string that starts empty and is destroyed with its scope.
struct UnkLuaString_l0c02f0 {
    u64 storage[sizeof(CRntString) / sizeof(u64)];

    UnkLuaString_l0c02f0() { fn_710007e6c4(this); }
    ~UnkLuaString_l0c02f0() { CRntString_Destroy(Get()); }
    CRntString* Get() { return reinterpret_cast<CRntString*>(this); }
};

// Reads the string at `index` into `out`, which stays as it is when there is none.
static inline void ReadString(lua_State* L, s32 index, UnkLuaString_l0c02f0* out) {
    if (lua_isstring(L, index)) {
        CRntString text(luaL_checkstring(L, index));
        CRntString_Assign(out->Get(), &text);
    }
}

// Returns whether the arguments fit the format, and, unless `allow_more` is set, whether they are all there are.
s32 fn_71010c02f0(lua_State* L, s32 mode, bool allow_more, const char* fmt, va_list args) {
    int required = 1;
    int idx = 1;
    int arg = 0;
    for (u64 i = 0; fmt[i] != '\0'; ++i, ++idx) {
        arg = idx + mode;
        if (!required && lua_type(L, arg) == LUA_TNONE)
            return 1;
        if (fmt[i] == '|') {
            required = 0;
            --idx;
            continue;
        }
        switch (fmt[i]) {
        case 'B': {
            auto* list = va_arg(args, UnkValueList_l0c02f0<bool>*);
            if (lua_istable(L, arg)) {
                lua_pushnil(L);
                while (lua_next(L, arg)) {
                    bool value = lua_isboolean(L, -1) ? fn_71010a4900(L, -1) != 0 : false;
                    list->Add(value);
                    lua_pop(L, 1);
                }
            }
            break;
        }
        case 'F': {
            auto* list = va_arg(args, UnkValueList_l0c02f0<f32>*);
            if (lua_istable(L, arg)) {
                lua_pushnil(L);
                while (lua_next(L, arg)) {
                    f32 value = 0.0f;
                    if (lua_isnumber(L, -1))
                        value = luaL_checknumber(L, -1);
                    list->Add(value);
                    lua_pop(L, 1);
                }
            }
            break;
        }
        case 'I': {
            auto* list = va_arg(args, UnkValueList_l0c02f0<s32>*);
            if (lua_istable(L, arg)) {
                lua_pushnil(L);
                while (lua_next(L, arg)) {
                    s32 value = 0;
                    if (lua_isnumber(L, -1))
                        value = luaL_checkinteger(L, -1);
                    list->Add(value);
                    lua_pop(L, 1);
                }
            }
            break;
        }
        case 'S': {
            auto* list = va_arg(args, UnkValueList_l0c02f0<CRntString>*);
            if (lua_istable(L, arg)) {
                lua_pushnil(L);
                while (lua_next(L, arg)) {
                    UnkLuaString_l0c02f0 value;
                    ReadString(L, -1, &value);
                    list->Add(*value.Get());
                    lua_pop(L, 1);
                }
            }
            break;
        }
        case '_':
            break;
        case 'b': {
            bool* out = va_arg(args, bool*);
            *out = fn_71010a4900(L, arg) != 0;
            break;
        }
        case 'd': {
            f64* out = va_arg(args, f64*);
            *out = luaL_checknumber(L, arg);
            break;
        }
        case 'f': {
            f32* out = va_arg(args, f32*);
            *out = luaL_checknumber(L, arg);
            break;
        }
        case 'i': {
            s32* out = va_arg(args, s32*);
            *out = luaL_checkinteger(L, arg);
            break;
        }
        case 'o': {
            void** out = va_arg(args, void**);
            auto** object = reinterpret_cast<UnkReadObject_l0c02f0**>(fn_7100fbc470(reinterpret_cast<char*>(L), arg));
            *out = object && *object ? (*object)->field_0x10 : nullptr;
            break;
        }
        case 's': {
            const char** out = va_arg(args, const char**);
            *out = luaL_checkstring(L, arg);
            break;
        }
        case 't':
            fn_71010befe0(L, va_arg(args, void*), arg);
            break;
        case 'v': {
            CVector3D* out = va_arg(args, CVector3D*);
            const auto* vector = reinterpret_cast<const CVector3D*>(fn_71010c1050(reinterpret_cast<char*>(L), arg));
            out->x = vector->x;
            out->y = vector->y;
            out->z = vector->z;
            break;
        }
        default:
            return 0;
        }
    }
    if (!allow_more && lua_gettop(L) != arg)
        return 0;
    return 1;
}
