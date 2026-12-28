// Unit 2618: the reflected member calls made from Lua. fn_7100fbe580 reads the Lua arguments from `first` on as
// reflected values, one for each type in the list, through the unit's argument reader; it stops at the first
// missing argument. fn_7100fbe7b0 calls the member function `name` of a typed value with them (or with the
// arguments handed over packed) and pushes the result.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "../../../lib/lua/lua.h"
#include "base/UnkHashStream.h"
#include "base/global/CRntVector.h"
#include "base/global/CRntVectorInsertElement.h"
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

namespace unk_static_init { struct UnkEnumType; }

using base::global::ConstructElement;
using base::global::CRntVector;
using base::global::CStrId;
using base::global::MoveElementsToNewBlock;
using base::reflection::Attributes;
using base::reflection::CType;
using base::reflection::FunctionArguments;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;
using unk_static_init::UnkEnumType;

// A reflected value that is destroyed with its scope.
struct UnkValue_lfbe7b0 : UnkReflValue {
    // Empty until a type is set.
    UnkValue_lfbe7b0() {
        data = nullptr;
        type = nullptr;
        alloc_flags = 2;
        by_reference = 1;
    }
    // A reference to `object` as a value of `type`.
    UnkValue_lfbe7b0(const CType* object_type, const void* object) {
        data = nullptr;
        type = nullptr;
        alloc_flags = 2;
        fn_71000a18d4(this, object_type, object, true);
    }
    UnkValue_lfbe7b0(const UnkValue_lfbe7b0& other) { fn_71000a179c(this, &other); }
    UnkValue_lfbe7b0& operator=(const UnkValue_lfbe7b0& other) {
        fn_71000a1ba4(reinterpret_cast<UnkAssignedRecord_a1ba4*>(this),
                      reinterpret_cast<const UnkAssignedRecord_a1ba4*>(&other));
        return *this;
    }
    ~UnkValue_lfbe7b0() { fn_71000a1c60(this); }
};
static_assert(sizeof(UnkValue_lfbe7b0) == 0x18, "UnkValue_lfbe7b0 layout");

struct UnkTypeSpan_lfbe7b0 {
    const CType* const* types;
    u64 count;

    const CType* const* begin() const { return types; }
    const CType* const* end() const { return types + count; }
};

// An array of values freed with its scope.
struct UnkValueList_lfbe7b0 : base::global::CRntVector<UnkValue_lfbe7b0> {
    using CRntVector::CRntVector;
    ~UnkValueList_lfbe7b0() {
        if (data) {
            for (u64 i = 0; i < count; ++i)
                data[i].~UnkValue_lfbe7b0();
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};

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

// The unit's argument reader (vtable 0x7101cab7c0): reads the Lua argument at `index` into each value
// it visits.
extern void* g_unk_7101cab7c0[] __attribute__((visibility("hidden")));

struct UnkLuaArgReader_lfbe580 {
    void** vtable;
    u32 kind;
    lua_State* L;
    int index;
};

// The address of a reflected value's object: inline when it fits in 8 bytes, else through
// its data pointer.
static inline void* ValueAddress(UnkReflValue* value) {
    if (value->by_reference == 1 || value->type->m_size > 8)
        return value->data;
    return value;
}

UnkValueList_lfbe7b0 fn_7100fbe580(lua_State* L, const UnkTypeSpan_lfbe7b0* types, int first) {
    UnkValueList_lfbe7b0 args(0xf);
    for (const CType* type : *types) {
        int index = first + args.count;
        if (lua_type(L, index) == LUA_TNONE)
            break;
        UnkLuaArgReader_lfbe580 reader;
        UnkValue_lfbe7b0 arg;
        fn_71000a2014(&arg, type);
        UnkReflTypedPtr pair;
        pair.type = const_cast<char*>(reinterpret_cast<const char*>(arg.type));
        pair.ptr = arg.type ? ValueAddress(&arg) : nullptr;
        reader.kind = 0;
        reader.vtable = g_unk_7101cab7c0;
        reader.L = L;
        reader.index = index;
        fn_71000a1784(reinterpret_cast<UnkFormatArgs*>(&pair), reinterpret_cast<UnkTextBuffer200*>(&reader));
        AppendElement(&args, arg);
    }
    return args;
}

struct UnkGameObjectTyped_ovb0115 {
    char* type;
    void* obj;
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
struct UnkPackedArgs_lfbe7b0 : base::global::CRntFile {
    base::global::CRntVector<UnkValue_lfbe7b0> values;  // 0x38

    ~UnkPackedArgs_lfbe7b0() {
        fn_710007c144(this);
        values.Free();
        fn_710007c0e4(this);
    }
};

UnkEnumType* fn_710009d884();   // base::reflection::refl_GetType<base::reflection::CTypedValue>
extern u8 g_unk_7101d58bd0[];  // the packed parameters' type descriptor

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

int fn_7100fbe7b0(lua_State* L, UnkGameObjectTyped_ovb0115* value, CStrId* name) {
    UnkFunction_lfbe7b0* function = static_cast<UnkFunction_lfbe7b0*>(fn_71000978e4(AsClass(value->type), name));
    if (!function)
        return 0;

    UnkValue_lfbe7b0 result;

    static const CStrId s_packedParams("RntFilePackedParams", true);
    const Attributes* attributes = function->Attrs();
    if (attributes->values.Find(s_packedParams) != attributes->values.End()) {
        if (UnkPackedArgs_lfbe7b0* packed = reinterpret_cast<UnkPackedArgs_lfbe7b0*>(fn_710109ead0(L, 2))) {
            UnkInlineValues_lfbe7b0 values;
            values.Add(UnkValue_lfbe7b0(reinterpret_cast<const CType*>(g_unk_7101d58bd0), packed));
            values.Add(UnkValue_lfbe7b0(reinterpret_cast<const CType*>(fn_710009d884()), &result));
            FunctionArguments args = {values.values(), values.count};
            function->Invoke(value, &args, 0);
            delete packed;
        }
    } else {
        UnkTypeSpan_lfbe7b0 params = {function->params.data, function->params.count};
        UnkValueList_lfbe7b0 values = fn_7100fbe580(L, &params, 2);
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
