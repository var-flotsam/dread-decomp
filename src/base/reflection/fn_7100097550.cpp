// Adding a reflected function to a class (fn_7100097550): the dictionary at CClass+0x110
// (CClass::m_functions: functions, 0xb8 bytes each, and a parallel array of their names), a
// reflected function's move constructor, and a class attribute read with a default.
//
// The types here are local views of layouts the rest of the code only declares
// (CRntSmallDictionary in CRntSmallDictionary.h, CFunction and Attributes in ReflectedAttributes.h); the
// static_asserts tie them together.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/animation/CBlendSpaceResource.h"
#include "base/global/UnkTwoStepStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflFunctionVtable.h"
#include "game/UnkTU83.h"

using base::global::CStrId;
using base::global::StringPoolEntry;
using base::reflection::CClass;
using base::reflection::CType;
using base::reflection::AttributeKey;
using base::reflection::Attributes;
using base::reflection::CFunction;

namespace refl_add_function {

// CRntSmallDictionary (CClass::m_functions) as this unit sees it: values and their names, side by side.
template <class T>
struct UnkKeyedArray {
    T* data;
    CStrId* keys;
    u32 count;
    u32 capacity;
    u32 step;
    u32 field_0x1c;
    base::IAllocator* allocator;

    UnkKeyedArray(const UnkKeyedArray& other)
        : data(other.data), keys(other.keys), count(other.count), capacity(other.capacity), step(other.step),
          field_0x1c(other.field_0x1c), allocator(other.allocator) {}

    // The element named `key`, or End().
    T* Find(const CStrId& key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i].data == key.data)
                return &data[i];
        return &data[count];
    }
    T* End() { return &data[count]; }
};
static_assert(sizeof(UnkKeyedArray<int>) == sizeof(base::global::CRntSmallDictionary<CStrId, CFunction>),
              "CRntSmallDictionary layout");

// base::global::CRntVector's layout, with the move constructor CFunction's uses.
template <class T>
struct UnkVectorView {
    T* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    UnkVectorView(UnkVectorView&& other)
        : data(other.data), count(other.count), capacity(other.capacity), step(other.step),
          field_0x14(other.field_0x14), flags(other.flags), allocator(other.allocator) {
        other.data = nullptr;
        other.count = 0;
        other.capacity = 0;
    }
};
static_assert(sizeof(UnkVectorView<void*>) == sizeof(base::global::CRntVector<void*>), "CRntVector layout");

// A reflected function (CFunction) with its whole layout.
struct UnkReflFunctionData {
    // The two fields after the keyed array. Their copy is read before the array's source is
    // cleared and written after it (the order the original's move constructor has).
    struct Pair {
        void* field_0x0;
        u32 field_0x8;
        template <class A>
        Pair(const Pair& other, A& moved_array) {
            moved_array.count = 0;
            void* a = other.field_0x0;
            u32 b = other.field_0x8;
            moved_array.data = nullptr;
            moved_array.keys = nullptr;
            field_0x8 = b;
            field_0x0 = a;
        }
    };

    void* vtbl;
    UnkVectorView<const CType*> params;
    UnkMovedStrId name;
    const CType* return_type;
    void* field_0x40;
    void* invoker;
    UnkKeyedArray<void> field_0x50;
    Pair field_0x78;
    UnkVectorView<void*> param_attrs;  // 0x38-byte parameter attribute containers
    union {
        u32 field_0xb0_w;
        struct {
            u16 field_0xb0;
            bool returns_reference;
            bool returns_const;
        };
    };

    UnkReflFunctionData();   // fn_710009a5b4
    ~UnkReflFunctionData();  // fn_710009aae8
    UnkReflFunctionData(UnkReflFunctionData&& other)
        : vtbl(g_unk_7101a1b460 + 0x10), params(static_cast<UnkVectorView<const CType*>&&>(other.params)),
          name(static_cast<UnkMovedStrId&&>(other.name)), return_type(other.return_type), field_0x40(other.field_0x40),
          invoker(other.invoker), field_0x50(other.field_0x50), field_0x78(other.field_0x78, other.field_0x50),
          param_attrs(static_cast<UnkVectorView<void*>&&>(other.param_attrs)), field_0xb0_w(other.field_0xb0_w) {}

    CFunction* Public() { return reinterpret_cast<CFunction*>(this); }
};
static_assert(sizeof(UnkReflFunctionData) == sizeof(CFunction), "CFunction layout");
static_assert(__builtin_offsetof(UnkReflFunctionData, return_type) == __builtin_offsetof(CFunction, return_type),
              "CFunction layout");
static_assert(__builtin_offsetof(UnkReflFunctionData, returns_reference) == __builtin_offsetof(CFunction, returns_reference),
              "CFunction layout");
static_assert(__builtin_offsetof(UnkReflFunctionData, returns_const) == __builtin_offsetof(CFunction, returns_const),
              "CFunction layout");

// An attribute value: stored in place, or through `ptr` when flagged (field_0x14 == 1) or
// larger than 8 bytes.
struct UnkReflAttrValue {
    void* ptr;
    const CType* type;
    u32 field_0x10;
    u32 field_0x14;
};

// Attributes: values keyed by the attribute key's name.
struct UnkReflAttrsData {
    UnkKeyedArray<UnkReflAttrValue> values;

    // The value of `key` if there is one of type T (or derived), else `def`.
    template <class T>
    const T& Get(const AttributeKey& key, const T& def) {
        UnkReflAttrValue* v = values.Find(key.name);
        if (v == values.End())
            return def;
        if (!v->type || !fn_710009d50c(v->type, base::reflection::ValueType<T>()))
            return def;
        if (v->field_0x14 == 1 || v->type->m_size >= 9)
            return *static_cast<const T*>(v->ptr);
        return *reinterpret_cast<const T*>(v);
    }
};

}  // namespace refl_add_function

using namespace refl_add_function;

// Grow the keyed array to `capacity`.
void fn_7100097f80(UnkKeyedArray<UnkReflFunctionData>* array, u32 capacity);

// Add a function named `name` to a class; null if the class already has one by that name. A
// class whose "_EditorOnly" attribute is set marks the new function the same way.
CFunction* AddReflectedFunction(CClass* cls, const CStrId& name) {
    auto& fns = *reinterpret_cast<UnkKeyedArray<UnkReflFunctionData>*>(&cls->m_functions);
    if (fns.Find(name) != fns.End())
        return nullptr;
    UnkReflFunctionData* fn;
    {
        UnkReflFunctionData init;
        if (fns.count == fns.capacity)
            fn_7100097f80(&fns, fns.step + fns.count);
        // The name's copy: the pointer is stored bytewise (the original reloads the count and
        // the array after it on both paths), then the string is retained.
        CStrId* key = &fns.keys[fns.count];
        StringPoolEntry* data = name.data;
        __builtin_memcpy(key, &data, sizeof(data));
        if (&g_string_pool->empty != data)
            ++data->ref_count;
        new (&fns.data[fns.count]) UnkReflFunctionData(static_cast<UnkReflFunctionData&&>(init));
        ++fns.count;
        fn = fns.count ? fns.End() - 1 : fns.data;
    }
    // NOTE: the volatile read keeps the default in memory, as the original reads the flag
    // through the selected pointer on every path; the behaviour is the same.
    auto* attrs = reinterpret_cast<UnkReflAttrsData*>(TypeAttributes(cls));
    if (*reinterpret_cast<const volatile u8*>(&attrs->Get<bool>(fn_710000d120(), g_unk_7101d5bdd8 != 0)))
        fn->Public()->Attrs()->Add<bool>(fn_710000d120(), true);
    return fn->Public();
}
