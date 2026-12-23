// Unit 2618: calls the reflected member function `name` of a typed value from Lua, with the Lua arguments
// converted to the parameter types (or handed over packed) and the result pushed. Names and layouts are
// placeholders.
#include <new>

#include "../../../lib/lua/lua.h"
#include "base/UnkHashStream.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/lua_lib.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::Attributes;
using base::reflection::CType;
using base::reflection::FunctionArguments;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

struct UnkGameObjectTyped_ovb0115 {
    char* type;
    void* obj;
};

// A reflected value that is destroyed with its scope.
struct UnkValue_lfbe7b0 : UnkReflValue {
    UnkValue_lfbe7b0() {}
    UnkValue_lfbe7b0(const UnkValue_lfbe7b0& other) { fn_71000a179c(this, &other); }
    UnkValue_lfbe7b0& operator=(const UnkValue_lfbe7b0& other) {
        fn_71000a1ba4(reinterpret_cast<UnkAssignedRecord_a1ba4*>(this),
                      reinterpret_cast<const UnkAssignedRecord_a1ba4*>(&other));
        return *this;
    }
    ~UnkValue_lfbe7b0() { fn_71000a1c60(this); }
};

// The reflected function (base::reflection::CFunction), with the flags its Invoke takes here.
struct UnkFunction_lfbe7b0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkValue_lfbe7b0 Invoke(void* object, const FunctionArguments* args, u32 flags);
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual const Attributes* Attrs() const;

    base::global::CRntVector<const CType*> params;
};

struct UnkTypeSpan_lfbe7b0 {
    const CType* const* types;
    u64 count;
};

struct UnkValueList_lfbe7b0 : base::global::CRntVector<UnkValue_lfbe7b0> {
    ~UnkValueList_lfbe7b0() { Free(); }
};

// Up to two values held in place.
struct UnkInlineValues_lfbe7b0 {
    u32 count = 0;
    u8 storage[2 * sizeof(UnkValue_lfbe7b0)];

    UnkValue_lfbe7b0* values() { return reinterpret_cast<UnkValue_lfbe7b0*>(storage); }
    void Add(const UnkValue_lfbe7b0& value) {
        new (&values()[count]) UnkValue_lfbe7b0(value);
        ++count;
    }
    ~UnkInlineValues_lfbe7b0() {
        for (u32 i = 0; i < count; ++i)
            values()[i].~UnkValue_lfbe7b0();
    }
};

struct UnkLuaArgs_ovb0109;
UnkLuaArgs_ovb0109* fn_710109ead0(lua_State* L, int first);

// The call's arguments read from the Lua stack: a file the values were read through and the values.
struct UnkPackedArgs_lfbe7b0 : UnkHashStream_0x38 {
    base::global::CRntVector<UnkValue_lfbe7b0> values;  // 0x38

    ~UnkPackedArgs_lfbe7b0() {
        fn_710007c144(this);
        values.Free();
        fn_710007c0e4(this);
    }
};

// Defined in this unit: the original caller keeps the returned list's data and count in registers across
// Invoke, which this compiler does only when it sees this function's body in the same file.
UnkValueList_lfbe7b0 fn_7100fbe580(lua_State* L, const UnkTypeSpan_lfbe7b0& params, int first);
const CType* fn_710009d884();
extern char g_unk_7101d58bd0[];

struct UnkFormatArgs;
struct UnkTextBuffer200;

// The unit's small stack visitor (vtable 0x7101cab628, address point 0x7101cab638), as in
// src/script/lua_lib_PushTyped_A6_b72.cpp.
struct UnkLuaVisitor_ovb0016 {
    void** vtable;
    u32 kind;
    void* state;
    s32 arg0;
    s32 arg1;
    s32 result;
};

static inline s32 PushTyped(void* state, UnkReflTypedPtr* value, s32 arg0, s32 arg1) {
    UnkLuaVisitor_ovb0016 v;
    v.kind = 1;
    v.vtable = g_unk_7101cab638;
    v.state = state;
    v.arg0 = arg0;
    v.arg1 = arg1;
    v.result = 0;
    fn_71000a1784(reinterpret_cast<UnkFormatArgs*>(value), reinterpret_cast<UnkTextBuffer200*>(&v));
    return v.result;
}

// `type` if it describes a class (or one derived from it), else null.
static inline char* AsClass(char* type) {
    return type && fn_710009d50c(reinterpret_cast<const ReflectedObject*>(type)->refl_GetDynamicClass(),
                                 fn_7100096100())
               ? type
               : nullptr;
}

// The address of a reflected value's object: inline when it fits in 8 bytes, else through
// its data pointer.
static inline void* ValueAddress(UnkReflValue* value) {
    if (value->by_reference == 1 || value->type->m_size > 8)
        return value->data;
    return value;
}

// A reference to `object` as a value of `type`.
static inline UnkValue_lfbe7b0 MakeReference(const CType* type, const void* object) {
    UnkValue_lfbe7b0 r;
    r.data = nullptr;
    r.type = nullptr;
    r.kind = 2;
    fn_71000a18d4(&r, type, object, true);
    return r;
}

int fn_7100fbe7b0(lua_State* L, UnkGameObjectTyped_ovb0115* value, CStrId* name) {
    UnkFunction_lfbe7b0* function = static_cast<UnkFunction_lfbe7b0*>(fn_71000978e4(AsClass(value->type), name));
    if (!function)
        return 0;

    UnkValue_lfbe7b0 result;
    result.data = nullptr;
    result.type = nullptr;
    result.kind = 2;
    result.by_reference = 1;

    static const CStrId s_packedParams("RntFilePackedParams", true);
    const Attributes* attributes = function->Attrs();
    if (attributes->values.Find(s_packedParams) != attributes->values.End()) {
        if (UnkPackedArgs_lfbe7b0* packed = reinterpret_cast<UnkPackedArgs_lfbe7b0*>(fn_710109ead0(L, 2))) {
            UnkInlineValues_lfbe7b0 values;
            values.Add(MakeReference(reinterpret_cast<const CType*>(g_unk_7101d58bd0), packed));
            values.Add(MakeReference(fn_710009d884(), &result));
            FunctionArguments args = {values.values(), values.count};
            function->Invoke(value, &args, 0);
            delete packed;
        }
    } else {
        UnkTypeSpan_lfbe7b0 params = {function->params.data, function->params.count};
        UnkValueList_lfbe7b0 values = fn_7100fbe580(L, params, 2);
        FunctionArguments args = {values.data, values.count};
        result = function->Invoke(value, &args, 0);
    }

    if (!result.type)
        return 0;
    UnkReflTypedPtr typed;
    typed.type = const_cast<char*>(reinterpret_cast<const char*>(result.type));
    typed.ptr = ValueAddress(&result);
    return PushTyped(L, &typed, result.by_reference, 0);
}
