// Unit 2618: a collection's methods called from Lua: the count, the element at an index, adding an element,
// removing one by its key, clearing, and the first and last iterators. Only the count and the element are
// returned to Lua.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lua.h"
#include "base/UnkCloneHelpers.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/CCollectionType.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkReflValueArg.h"
#include "game/lua_lib.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using base::reflection::CClass;
using base::reflection::CCollectionType;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;
using base::reflection::UnkTypedRef;

const base::reflection::CType& fn_710000abbc();  // refl_GetType<float>

// The methods' names, built by the unit's static initialiser.
extern CStrId g_unk_71729efef0 __attribute__((visibility("hidden")));  // the count
extern CStrId g_unk_71729efef8 __attribute__((visibility("hidden")));  // the element at an index
extern CStrId g_unk_71729eff00 __attribute__((visibility("hidden")));  // add
extern CStrId g_unk_71729eff08 __attribute__((visibility("hidden")));  // remove
extern CStrId g_unk_71729eff10 __attribute__((visibility("hidden")));  // clear
extern CStrId g_unk_71729eff18 __attribute__((visibility("hidden")));  // the first iterator
extern CStrId g_unk_71729eff20 __attribute__((visibility("hidden")));  // the last iterator

struct UnkGameObjectTyped_ovb0115 {
    char* type;
    void* obj;
};

// A reflected value that is destroyed with its scope.
struct UnkValue_lfbebf0 : UnkReflValue {
    // Empty until a type is set.
    UnkValue_lfbebf0() {
        data = nullptr;
        type = nullptr;
        alloc_flags = 2;
        by_reference = 1;
    }
    UnkValue_lfbebf0(const UnkValue_lfbebf0& other) { fn_71000a179c(this, &other); }
    ~UnkValue_lfbebf0() { fn_71000a1c60(this); }
};

struct UnkLuaArgs_ovb0109;
UnkLuaArgs_ovb0109* fn_710109ead0(lua_State* L, int first);

// The call's arguments read from the Lua stack.
struct UnkCallArgs_lfbebf0 {
    u8 pad_0x0[0x38];
    CRntVector<UnkValue_lfbebf0> values;  // 0x38
};

struct Unk1_7100095ff4;
void fn_7100095ff4(Unk1_7100095ff4* self, u32 count);  // resizes the array

// The value at `index`, the array grown to hold it when it may grow.
static inline UnkValue_lfbebf0& ValueAt(CRntVector<UnkValue_lfbebf0>& values, u32 index) {
    if (values.grow_on_access && values.count <= index) {
        if (values.capacity <= index && values.step != 0)
            values.Reserve((index / values.step + 1) * values.step);
        fn_7100095ff4(reinterpret_cast<Unk1_7100095ff4*>(&values), index + 1);
    }
    return values.data[index];
}

// Where a reflected value's data is: inline when small, else behind its pointer.
static inline void* ValueData(UnkReflValue* value) {
    if (value->by_reference == 1 || value->type->m_size > 8)
        return value->data;
    return value;
}

static inline void* ValueAddress(UnkReflValue* value) {
    return value->type ? ValueData(value) : nullptr;
}

static inline bool IsKindOf(const char* type, const CClass* (*get_class)()) {
    const CType* cls = reinterpret_cast<const ReflectedObject*>(type)->refl_GetDynamicClass();
    return fn_710009d50c(cls, get_class());
}

// `type` if it describes a collection, else null.
static inline const CCollectionType* AsCollection(const char* type) {
    return type && IsKindOf(type, fn_71000986d0) ? reinterpret_cast<const CCollectionType*>(type) : nullptr;
}

// Whether the object is of exactly this collection type.
static inline bool IsOf(const UnkGameObjectTyped_ovb0115* object, const CCollectionType* collection) {
    return reinterpret_cast<const CCollectionType*>(object->type) == collection;
}

using CountFn_lfbebf0 = u64 (*)(const void* collection);
using ClearFn_lfbebf0 = void (*)(void* collection);
using AddFn_lfbebf0 = void (*)(void* collection, void* key, void* element);
using EraseFn_lfbebf0 = void (*)(void* collection, void* key);
using AtFn_lfbebf0 = void* (*)(void* collection, u64 index);
using IteratorFn_lfbebf0 = void (*)(void* collection, void* out);

inline u64 Count_lfbebf0(const CCollectionType* collection, const UnkTypedRef* object) {
    if (collection->m_count && object->type == collection)
        return reinterpret_cast<CountFn_lfbebf0>(collection->m_count)(object->ptr);
    return 0;
}

inline u64 CountOf_lfbebf0(const UnkGameObjectTyped_ovb0115* value) {
    const CCollectionType* collection = AsCollection(value->type);
    UnkTypedRef object;
    fn_71000a16e0(&object, reinterpret_cast<const CType*>(value->type), value->obj);
    return Count_lfbebf0(collection, &object);
}

inline void* ElementAt_lfbebf0(const CCollectionType* collection, const UnkGameObjectTyped_ovb0115* object, u64 index) {
    if (collection->m_at && IsOf(object, collection))
        return reinterpret_cast<AtFn_lfbebf0>(collection->m_at)(object->obj, index);
    return nullptr;
}

inline void Add_lfbebf0(const CCollectionType* collection, const UnkGameObjectTyped_ovb0115* object,
                       const UnkReflValueArg* key, const UnkReflValueArg* element) {
    if (collection->m_add_copy && IsOf(object, collection) && collection->m_key == key->type &&
        collection->m_element == element->type)
        reinterpret_cast<AddFn_lfbebf0>(collection->m_add_copy)(object->obj, key->ptr, element->ptr);
}

inline void Erase_lfbebf0(const CCollectionType* collection, const UnkGameObjectTyped_ovb0115* object,
                         const UnkReflValueArg* key) {
    if (collection->m_erase && IsOf(object, collection) && collection->m_key == key->type)
        reinterpret_cast<EraseFn_lfbebf0>(collection->m_erase)(object->obj, key->ptr);
}

inline void Clear_lfbebf0(const CCollectionType* collection, const UnkGameObjectTyped_ovb0115* object) {
    if (collection->m_clear && IsOf(object, collection))
        reinterpret_cast<ClearFn_lfbebf0>(collection->m_clear)(object->obj);
}

inline UnkValue_lfbebf0 ConstBegin_lfbebf0(const CCollectionType* collection, const UnkGameObjectTyped_ovb0115* object) {
    UnkValue_lfbebf0 result;
    if (collection->m_const_iterator && collection->m_const_begin && IsOf(object, collection)) {
        fn_71000a2014(&result, collection->m_const_iterator);
        reinterpret_cast<IteratorFn_lfbebf0>(collection->m_const_begin)(object->obj, ValueAddress(&result));
    }
    return result;
}

inline UnkValue_lfbebf0 ConstEnd_lfbebf0(const CCollectionType* collection, const UnkGameObjectTyped_ovb0115* object) {
    UnkValue_lfbebf0 result;
    if (collection->m_const_iterator && collection->m_const_end && IsOf(object, collection)) {
        fn_71000a2014(&result, collection->m_const_iterator);
        reinterpret_cast<IteratorFn_lfbebf0>(collection->m_const_end)(object->obj, ValueAddress(&result));
    }
    return result;
}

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

// The same for the value's dynamic type (fn_7100fbde70, inlined).
static inline s32 PushDynamic(void* state, const UnkReflValueArg& value, s32 arg0, s32 arg1) {
    UnkLuaVisitor_ovb0016 v;
    v.kind = 1;
    v.vtable = g_unk_7101cab638;
    v.state = state;
    v.arg0 = arg0;
    v.arg1 = arg1;
    v.result = 0;
    void* object = value.ptr;
    UnkGameObjectTyped_ovb0115 typed = {
        fn_710009dcd8(const_cast<char*>(reinterpret_cast<const char*>(value.type)), object), object};
    fn_71000a1784(reinterpret_cast<UnkFormatArgs*>(&typed), reinterpret_cast<UnkTextBuffer200*>(&v));
    return v.result;
}

static inline s32 PushValue(void* state, const UnkReflValue* value, s32 arg0, s32 arg1) {
    UnkReflValueArg ref;
    fn_71000a1710(&ref, value);
    return PushDynamic(state, ref, arg0, arg1);
}

int fn_7100fbebf0(lua_State* L, UnkGameObjectTyped_ovb0115* value, CStrId* name) {
    UnkCallArgs_lfbebf0* args = reinterpret_cast<UnkCallArgs_lfbebf0*>(fn_710109ead0(L, 2));

    if (*name == g_unk_71729efef0) {
        lua_pushinteger(L, CountOf_lfbebf0(value));
        return 1;
    }
    if (*name == g_unk_71729efef8) {
        if (args && args->values.count == 1) {
            UnkValue_lfbebf0& index = ValueAt(args->values, 0);
            if (index.type && fn_710009d50c(index.type, &fn_710000abbc())) {
                f32 position = *static_cast<const f32*>(ValueData(&index));
                const CCollectionType* collection = AsCollection(value->type);
                void* element = ElementAt_lfbebf0(collection, value, static_cast<u64>(position));
                if (!element)
                    return 0;
                const CType* type = collection->m_element;
                if (!type)
                    return 0;
                UnkReflTypedPtr typed;
                typed.type = fn_710009dcd8(const_cast<char*>(reinterpret_cast<const char*>(type)), element);
                typed.ptr = element;
                return PushTyped(L, &typed, 1, 0);
            }
        }
    } else if (*name == g_unk_71729eff00) {
        if (args && args->values.count == 2) {
            UnkReflValueArg key;
            fn_71000a1710(&key, &ValueAt(args->values, 0));
            UnkReflValueArg element;
            fn_71000a1710(&element, &ValueAt(args->values, 1));
            Add_lfbebf0(AsCollection(value->type), value, &key, &element);
        }
    } else if (*name == g_unk_71729eff08) {
        if (args && args->values.count == 1) {
            UnkReflValueArg key;
            fn_71000a1710(&key, &ValueAt(args->values, 0));
            Erase_lfbebf0(AsCollection(value->type), value, &key);
        }
    } else if (*name == g_unk_71729eff10) {
        if (args && args->values.count == 0)
            Clear_lfbebf0(AsCollection(value->type), value);
    } else if (*name == g_unk_71729eff18) {
        if (args && args->values.count == 0) {
            UnkValue_lfbebf0 iterator = ConstBegin_lfbebf0(AsCollection(value->type), value);
            PushValue(L, &iterator, 0, 0);
        }
    } else if (*name == g_unk_71729eff20) {
        if (args && args->values.count == 0) {
            UnkValue_lfbebf0 iterator = ConstEnd_lfbebf0(AsCollection(value->type), value);
            PushValue(L, &iterator, 0, 0);
        }
    }
    return 0;
}
