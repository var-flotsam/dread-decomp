// Unit 2673 (tools/tu_map.py): fn_710109ead0 reads up to sixteen Lua arguments from `first` on: bools, numbers,
// strings, vectors, display objects and game objects, each written to a file and kept as a reflected value. The
// list is returned at the first missing argument; with sixteen there is none.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "../../../lib/lua/lauxlib.h"
#include "../../../lib/lua/lua.h"
#include "base/UnkHashStream.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CRntVectorInsertElement.h"
#include "base/math/CVector.h"
#include "base/reflection.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkLuaDisplayObject_ovb0109.h"
#include "game/UnkTU2676.h"
#include "game/UnkTU56.h"
#include "game/lua_lib.h"
#include "types.h"

using base::global::ConstructElement;
using base::global::CRntString;
using base::global::CRntVector;
using base::global::MoveElementsToNewBlock;
using base::math::CVector3D;
using base::reflection::CType;
using base::reflection::UnkReflValue;

const base::reflection::CType& fn_710000d228();  // refl_GetType<bool>
const base::reflection::CType& fn_710000abbc();  // refl_GetType<float>
const base::reflection::CType& fn_7100007f84();  // refl_GetType<base::global::CRntString>
const base::reflection::CType& fn_71000246e4();  // refl_GetType<base::math::CVector3D>
const base::reflection::CType* fn_7100fbc390();  // refl_GetType<luaGameObject*>

// An argument's reflected type.
static inline const CType* TypeOf(const bool&) { return &fn_710000d228(); }
static inline const CType* TypeOf(const f32&) { return &fn_710000abbc(); }
static inline const CType* TypeOf(const CRntString&) { return &fn_7100007f84(); }
static inline const CType* TypeOf(const CVector3D&) { return &fn_71000246e4(); }
static inline const CType* TypeOf(UnkWeakTarget* const&) { return fn_7100fc036c(); }
static inline const CType* TypeOf(void* const&) { return fn_7100fbc390(); }

// A reflected value that is destroyed with its scope.
struct UnkValue_l09ead0 : UnkReflValue {
    // Holds a copy of `object`.
    template <class T>
    explicit UnkValue_l09ead0(const T& object) {
        const CType* object_type = TypeOf(object);
        data = nullptr;
        type = nullptr;
        alloc_flags = 2;
        fn_71000a18d4(this, object_type, &object, false);
    }
    UnkValue_l09ead0(const UnkValue_l09ead0& other) { fn_71000a179c(this, &other); }
    ~UnkValue_l09ead0() { fn_71000a1c60(this); }
};
static_assert(sizeof(UnkValue_l09ead0) == 0x18, "layout");

// The file the arguments are written to.
struct UnkArgsFile_l09ead0 : base::global::CRntFile {
    UnkArgsFile_l09ead0() { fn_710007be8c(this, 0x16, nullptr); }
};

// The arguments: the file and their values.
struct UnkArgs_l09ead0 : UnkArgsFile_l09ead0 {
    CRntVector<UnkValue_l09ead0> values;  // 0x38

    UnkArgs_l09ead0() : values(0xf) {}
};
static_assert(sizeof(UnkArgs_l09ead0) == 0x60, "layout");

// Copies `value` in at the end, growing like CRntVector::PushBack, including its hang.
template <class T>
static inline void AppendElement(CRntVector<T>* v, const T& value) {
    u32 n = v->count;
    u32 cap = v->capacity;
    u32 new_capacity = cap;
    if (cap <= n && v->step != 0)
        new_capacity = v->GrownCapacity(n);
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    if (cap < new_capacity) {
        void* block = MoveElementsToNewBlock(v, new_capacity);
        n = v->count;
        v->data = static_cast<T*>(block);
        v->capacity = new_capacity;
    }
    ConstructElement(&v->data[n], value);
    ++v->count;
}

// The vector a userdata holds.
static inline CVector3D VectorOf(const CVector3D* userdata) {
    return *userdata;
}

struct UnkLuaArgs_ovb0109;

UnkLuaArgs_ovb0109* fn_710109ead0(lua_State* L, int first) {
    UnkArgs_l09ead0* args = new (AllocateObject(sizeof(UnkArgs_l09ead0), 6)) UnkArgs_l09ead0();
    for (int i = 0; i < 16; ++i) {
        const int index = i + first;
        void* object;
        switch (lua_type(L, index)) {
        case LUA_TNONE:
            return reinterpret_cast<UnkLuaArgs_ovb0109*>(args);
        case LUA_TUSERDATA:
            if (auto* vector = static_cast<const CVector3D*>(fn_71010a4740(L, index, "base::math::CVector3D"))) {
                CRntFile_WriteFormat(args, "fff", vector->x, vector->y, vector->z);
                CVector3D value = VectorOf(vector);
                AppendElement(&args->values, UnkValue_l09ead0(value));
            } else if (auto* handle = static_cast<UnkLuaDisplayObject_ovb0109*>(
                           fn_71010a4740(L, index, "__DisplayObjectType"))) {
                CRntFile_WriteFormat(args, "o", handle);
                UnkWeakTarget* value = handle->Get();
                AppendElement(&args->values, UnkValue_l09ead0(value));
            } else {
                object = fn_71010a4740(L, index, "__GameObjectType");
                if (object) {
                    CRntFile_WriteFormat(args, "o", object);
                    AppendElement(&args->values, UnkValue_l09ead0(object));
                }
            }
            break;
        case LUA_TBOOLEAN: {
            bool value = fn_71010a4900(L, index) != 0;
            CRntFile_WriteFormat(args, "b", value);
            AppendElement(&args->values, UnkValue_l09ead0(value));
            break;
        }
        case LUA_TNUMBER: {
            f32 value = luaL_checknumber(L, index);
            CRntFile_WriteFormat(args, "f", value);
            AppendElement(&args->values, UnkValue_l09ead0(value));
            break;
        }
        case LUA_TSTRING: {
            const char* text = luaL_checkstring(L, index);
            CRntFile_WriteFormat(args, "s", text);
            AppendElement(&args->values, UnkValue_l09ead0(CRntString(text)));
            break;
        }
        }
    }
    return nullptr;
}
