// Unit 94 (base::serialization::CTypedRefWriter's unit): begins an element of the innermost context's collection:
// opens a context for the element's value and points it at the element under the key, at the arguments of the
// function that creates elements, or at a new value. Answers 1 to read the element and 2, with the context closed
// again, to skip it.
#include "base/UnkCloneHelpers.h"
#include "base/UnkNoArg.h"
#include "base/reflection.h"
#include "base/reflection/CClass.h"
#include "base/reflection/CCollectionType.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflParam.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "base/serialization/CTypedRefWriter/SBaseContext.h"
#include "game/UnkTU80.h"
#include "game/UnkTypedRefEntry_f29a0.h"
#include "types.h"

using base::reflection::AttributeKey;
using base::reflection::Attributes;
using base::reflection::CCollectionType;
using base::reflection::CType;
using base::reflection::CVariable;
using base::reflection::ReflectedObject;
using base::reflection::TypedValueRef;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;
using base::reflection::UnkTypedRef;

struct UnkReflCallOwner;
struct UnkReflSelf;
struct UnkUnit94Entry;
struct UnkUnit94Holder;

UnkUnit94Entry* fn_71000f0f38(UnkUnit94Holder* self, const CType* type);
u64 fn_71000f01d0(void* call, UnkReflCallOwner* owner, void*, const UnkEnumType* callee, const UnkReflValue* key,
                  UnkReflSelf* self);

extern void* g_unk_7101a1b958[];  // the text writer's vtable

// Writes a reflected value as text into its own buffer.
struct UnkTextWriter_l0f1c94 {
    void** vtable;
    u32 kind;
    char text[0x200];

    UnkTextWriter_l0f1c94() {
        kind = 0;
        vtable = g_unk_7101a1b958 + 2;
        for (char& c : text)
            c = 0;
    }
};

// The context of an object: the value being read and the field it is at.
struct UnkObjectContext_l0f1c94 {
    const CType* type;
    UnkReflValue value;  // 0x8
    u8 pad_0x20[0x60];
    const CVariable* field;  // 0x80
};

// The context of a collection, or of an element: the value being read, the context it belongs to, and how its
// elements are made.
struct UnkElementContext_l0f1c94 {
    const CType* type;
    UnkReflValue value;                 // 0x8
    UnkObjectContext_l0f1c94* parent;   // 0x20
    UnkReflValue object;                // 0x28: what the constructor is called on
    void* constructor;                  // 0x40: called with the arguments once they are all read
    u8 arguments[0x28];                 // 0x48
    u32 bound_arguments;                // 0x70
    void* element_reader;               // 0x78
    UnkReflSelf* element_type;          // 0x80
    void* create_element;               // 0x88
    void* read_element;                 // 0x90
    bool field_0x98;
    UnkReflValue key;           // 0xa0
    bool has_element;           // 0xb8
    UnkReflSelf* dynamic_type;  // 0xc0
};
static_assert(__builtin_offsetof(UnkElementContext_l0f1c94, dynamic_type) == 0xc0, "context layout");

struct UnkTypedRefWriter {
    u32 field_0x0;
    u32 count;
    alignas(8) u8 storage[sizeof(UnkTypedRefEntry_f29a0)];

    UnkTypedRefEntry_f29a0* entries() { return reinterpret_cast<UnkTypedRefEntry_f29a0*>(storage); }
};

// Sets the number of contexts: the ones dropped have their held storage destroyed, the ones added
// start empty.
static inline void SetCount(UnkTypedRefWriter* self, u32 count) {
    if (count < self->count) {
        for (u64 i = count; i < self->count; ++i) {
            UnkTypedRefEntry_f29a0& entry = self->entries()[i];
            if (entry.storage_type) {
                entry.storage_type->destroy(entry.storage);
                entry.storage_type = nullptr;
            }
        }
    } else {
        for (u64 i = self->count; i < count; ++i) {
            self->entries()[i].context = nullptr;
            self->entries()[i].storage_type = nullptr;
        }
    }
    self->count = count;
}

// Where a reflected value's data is: inline when it fits in 8 bytes, else through `data`.
static inline void* ValueAddress(const UnkReflValue& value) {
    if (!value.type)
        return nullptr;
    if (value.by_reference == 1 || value.type->m_size > 8)
        return value.data;
    return const_cast<UnkReflValue*>(&value);
}

// Rebuilds a value as a reference to an object of type `type`.
static inline void SetReference(UnkReflValue* value, const CType* type, const void* object) {
    fn_71000a1c60(value);
    fn_71000a18d4(value, type, object, true);
}

static inline const CCollectionType* AsCollection(const CType* type) {
    if (!type)
        return nullptr;
    const CType* dynamic = reinterpret_cast<const ReflectedObject*>(type)->refl_GetDynamicClass();
    return fn_710009d50c(dynamic, fn_71000986d0()) ? static_cast<const CCollectionType*>(type) : nullptr;
}

// The element of `container` under `key`; empty when it has none.
static inline UnkTypedRef FindElement(const CCollectionType* collection, const UnkTypedRef& container,
                                      const UnkTypedRef& key) {
    if (!collection->m_find || container.type != collection)
        return {nullptr, nullptr};
    if (collection->m_key != key.type && !fn_710009d52c(key.type, collection->m_key))
        return {nullptr, nullptr};
    void* found = reinterpret_cast<void* (*)(void*, const void*)>(collection->m_find)(container.ptr, key.ptr);
    return {found ? collection->m_element : nullptr, found};
}

// The bool attribute under `key`, or `fallback` without one.
static inline const bool& GetBool(const Attributes& attrs, const AttributeKey& key, const bool& fallback) {
    const UnkReflValue* found = attrs.values.Find(key.name);
    if (found != attrs.values.End() && found->type &&
        fn_710009d50c(found->type, base::reflection::ValueType<bool>()))
        return *static_cast<const bool*>(ValueAddress(*found));
    return fallback;
}

// A reference to what a value holds.
struct UnkValueRef_l0f1c94 : UnkReflTypedPtr {
    explicit UnkValueRef_l0f1c94(const UnkReflValue& value) {
        type = reinterpret_cast<char*>(const_cast<CType*>(value.type));
        ptr = ValueAddress(value);
    }
};

s32 fn_71000f1c94(UnkReadTarget* target, UnkReadFrame_0108f0* frame, const TypedValueRef* key, const CType* type,
                  u32 version) {
    auto* self = reinterpret_cast<UnkTypedRefWriter*>(target);
    auto* collection_type = reinterpret_cast<const CCollectionType*>(frame);
    auto* context = static_cast<UnkElementContext_l0f1c94*>(self->entries()[self->count - 1].context);
    UnkTypedRef container = {context->value.type, ValueAddress(context->value)};
    SetReference(&context->key, key->type, key->value);
    context->dynamic_type = reinterpret_cast<UnkReflSelf*>(const_cast<CType*>(type));

    auto* child = reinterpret_cast<UnkElementContext_l0f1c94*>(
        fn_71000f0f38(reinterpret_cast<UnkUnit94Holder*>(self), collection_type->m_element));
    child->element_reader = context->read_element;
    if (version != 1) {
        UnkTypedRef key_ref;
        fn_71000a174c(&key_ref, key);
        UnkTypedRef element = FindElement(AsCollection(container.type), container, key_ref);
        SetReference(&child->value, element.type, element.ptr);
    }

    const bool is_found = child->value.type != nullptr;
    context->field_0x98 = false;
    context->has_element = is_found;
    bool is_fixed = false;
    if (context->parent && context->parent->field)
        is_fixed = GetBool(context->parent->field->attrs, base::reflection::attr::FixedCollection(), false);

    const bool has_element = context->has_element;
    const bool is_checked = type && is_fixed;
    bool is_skipped = false;
    if (version != 0 && !has_element) {
        if (is_fixed) {
            // A fixed collection takes no new elements. The key's text is not used.
            UnkTextWriter_l0f1c94 writer;
            UnkTypedRef key_ref = {context->key.type, ValueAddress(context->key)};
            fn_71000a1784(reinterpret_cast<UnkFormatArgs*>(&key_ref), reinterpret_cast<UnkTextBuffer200*>(&writer));
            is_skipped = true;
        } else if (context->create_element) {
            context->field_0x98 = true;
            child->constructor = context->create_element;
            const UnkReflValue& object = context->parent->value;
            SetReference(&child->object, object.type, ValueAddress(object));
            UnkReflSelf* const element_type = context->element_type;
            UnkReflSelf* const dynamic_type = context->dynamic_type;
            UnkReflSelf* const argument_type = dynamic_type ? dynamic_type : element_type;
            using BindFn = u64 (*)(void*, const CType*, UnkNoArg, void*, const UnkReflValue*, UnkReflSelf*);
            child->bound_arguments = reinterpret_cast<BindFn>(&fn_71000f01d0)(
                child->arguments, context->type, UnkNoArg(), context->create_element, &context->key,
                argument_type);
        } else {
            fn_71000a2014(&child->value, collection_type->m_element);
        }
    } else if (is_checked && has_element) {
        UnkReflTypedPtr dynamic = fn_710009c460(UnkValueRef_l0f1c94(child->value));
        is_skipped = !fn_710009d50c(reinterpret_cast<const CType*>(dynamic.type), type);
    }

    if (is_skipped || ((context->create_element == nullptr) & (child->value.type == nullptr))) {
        SetCount(self, self->count - 1);
        return 2;
    }
    return 1;
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
