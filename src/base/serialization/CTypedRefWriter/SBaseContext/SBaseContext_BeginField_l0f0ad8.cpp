// Unit 94 (base::serialization::CTypedRefWriter's unit): begins a field of the innermost context's object: opens a
// context for the field's value, finds the function that takes the field's elements, and points the new context at
// the field or at a value to fill.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/StringPoolInternals.h"
#include "base/reflection.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReadObjectFields.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/IsLinkAttributeSet.h"
#include "game/UnkTU85.h"
#include "game/UnkTunableReflValue.h"
#include "types.h"

using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;
using base::reflection::AttributeKey;
using base::reflection::CClass;
using base::reflection::CFunction;
using base::reflection::CType;
using base::reflection::CVariable;
using base::reflection::ReflectedObjectDestructorFirst;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;
using base::reflection::UnkTypedRef;

struct UnkReflFunctionEx_7100095bdc;
struct UnkUnit94Entry;
struct UnkUnit94Holder;

void fn_7100095684(UnkReflFunctionEx_7100095bdc* self, void* owner, const UnkReflValue* value, void* x3);
void fn_71000a1a24(UnkReflValue* out, const UnkTypedRef* v, u32 by_ref, u32 kind);
bool fn_71000e74bc(UnkReflField* field);  // whether a field without an accessor can be set
UnkReflValue fn_71000e8044(void* cls, const AttributeKey& key);
UnkUnit94Entry* fn_71000f0f38(UnkUnit94Holder* self, const CType* type);
void fn_71000f3030(void* call, UnkReflValue* value);

// Where a reflected value's data is: inline when it fits in 8 bytes, else through `data`.
static inline void* ValueAddress(UnkReflValue& value) {
    if (!value.type)
        return nullptr;
    if (value.by_reference == 1 || value.type->m_size > 8)
        return value.data;
    return &value;
}

// A reflected value that releases what it holds.
struct UnkContextValue_l0f0ad8 : UnkReflValue {
    UnkContextValue_l0f0ad8() {
        data = nullptr;
        type = nullptr;
        alloc_flags = 2;
        by_reference = 1;
    }
    ~UnkContextValue_l0f0ad8() { fn_71000a1c60(this); }
};

// Rebuilds a value from an object of type `type`, as a reference to it or as a copy.
static inline void SetValue(UnkReflValue* value, const CType* type, const void* object, u32 by_ref) {
    fn_71000a1c60(value);
    fn_71000a18d4(value, type, object, by_ref);
}

// One context of the stack: the value being read, the context it belongs to, and how its elements are made.
struct UnkFieldContext_l0f0ad8 {
    void* vtable;
    UnkReflValue value;               // 0x8
    UnkFieldContext_l0f0ad8* parent;  // 0x20
    u8 pad_0x28[0x18];
    void* constructor;                                     // 0x40: called with the arguments once they are all read
    CRntVector<UnkContextValue_l0f0ad8> arguments;         // 0x48
    u8 pad_0x70[0x8];
    ReflectedObjectDestructorFirst* element_reader;        // 0x78
    const CVariable* field;                                // 0x80
    ReflectedObjectDestructorFirst* owned_element_reader;  // 0x88
};
static_assert(__builtin_offsetof(UnkFieldContext_l0f0ad8, owned_element_reader) == 0x88, "context layout");

struct UnkFieldEntry_l0f0ad8 {
    UnkFieldContext_l0f0ad8* context;
    u8 storage[0xc8];
    const CType* storage_type;
};
static_assert(sizeof(UnkFieldEntry_l0f0ad8) == 0xd8, "entry layout");

// The writer's context stack: a count and storage for 100 entries.
struct UnkFieldStack_l0f0ad8 {
    u32 count;
    u8 storage[100 * sizeof(UnkFieldEntry_l0f0ad8)];

    UnkFieldContext_l0f0ad8* Top() {
        return reinterpret_cast<UnkFieldEntry_l0f0ad8*>(&storage[(count - 1) * sizeof(UnkFieldEntry_l0f0ad8)])->context;
    }
};

struct UnkFieldWriter_l0f0ad8 {
    u32 field_0x0;
    UnkFieldStack_l0f0ad8 stack;  // 0x4
};

// Adds a default-constructed value of `type` to the arguments.
static inline void AddArgument(CRntVector<UnkContextValue_l0f0ad8>* arguments, const CType* type) {
    UnkContextValue_l0f0ad8 argument;
    fn_71000a2014(&argument, type);
    fn_71000f3030(arguments, &argument);
}

s32 fn_71000f0ad8(UnkReadTarget* self, const CClass* cls, const CVariable* field, const CType* type) {
    if (!fn_71000e7354(reinterpret_cast<const UnkFieldInfo_71000e7354*>(field)))
        return 0;
    UnkFieldContext_l0f0ad8* context = reinterpret_cast<UnkFieldWriter_l0f0ad8*>(self)->stack.Top();
    context->field = field;
    auto* child = reinterpret_cast<UnkFieldContext_l0f0ad8*>(
        fn_71000f0f38(reinterpret_cast<UnkUnit94Holder*>(self), field->type));
    child->parent = context;

    if (!context->value.type && context->constructor) {
        // The object is not made yet: the field is one of its constructor's arguments.
        AddArgument(&context->arguments, field->type);
        UnkReflValue& last = context->arguments.end()[-1];
        SetValue(&child->value, last.type, ValueAddress(last), true);
        return 1;
    }

    UnkTypedRef object = {context->value.type, ValueAddress(context->value)};
    UnkReflValue attribute =
        fn_71000e8044(const_cast<CVariable*>(field), base::reflection::attr::AfterElementDeserialization());
    if (attribute.type) {
        const auto* names = static_cast<const CRntVector<CRntString>*>(ValueAddress(attribute));
        if (names->count != 0 &&
            StringBuffer_Differs(reinterpret_cast<char*>(const_cast<CRntString*>(names->data)), g_empty_text)) {
            CStrId name(names->data[0], true);
            const CFunction* function = cls->m_functions.Find(name);
            // Binds the function to the object, for the elements to be passed to it.
            UnkTypedRef ref = {object.type, object.ptr};
            UnkReflValue target;
            fn_71000a1a24(&target, &ref, 1, 2);
            CRntVector<UnkContextValue_l0f0ad8> arguments(0xf);
            void* call = operator new(0x128);
            reinterpret_cast<void (*)(void*, const CFunction*, const UnkReflValue*, void*, u32)>(&fn_7100095684)(
                call, function, &target, &arguments, 1);
            ReflectedObjectDestructorFirst* old = context->owned_element_reader;
            context->owned_element_reader = static_cast<ReflectedObjectDestructorFirst*>(call);
            if (old)
                delete old;
            arguments.Free();
            fn_71000a1c60(&target);
            child->element_reader = context->owned_element_reader;
        }
    }

    auto* handle = reinterpret_cast<UnkTunableFieldHandle*>(const_cast<CVariable*>(field));
    auto* refl_field = reinterpret_cast<UnkReflField*>(const_cast<CVariable*>(field));
    auto* source = reinterpret_cast<const UnkReflTypedPtr*>(&object);
    if (field->setter.storage) {
        if (field->getter.storage || fn_71000e750c(handle)) {
            UnkTunableReflValue value = fn_71000e76dc(handle, source);
            SetValue(&child->value, value.type, ValueAddress(value), false);
        } else {
            fn_71000a2014(&child->value, field->type);
        }
    } else if (fn_71000e74bc(refl_field)) {
        UnkReflTypedPtr member = GetReflectedFieldTypedPtr(refl_field, source);
        SetValue(&child->value, reinterpret_cast<const CType*>(member.type), member.ptr, true);
    } else {
        UnkTunableReflValue value = fn_71000e76dc(handle, source);
        fn_71000a1ba4(reinterpret_cast<UnkAssignedRecord_a1ba4*>(&child->value),
                      reinterpret_cast<const UnkAssignedRecord_a1ba4*>(&value));
    }
    fn_71000a1c60(&attribute);
    return 1;
}
