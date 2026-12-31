// Unit 94 (base::serialization::CTypedRefWriter's unit): begins the object a pointer value points to: opens a context
// for it and points that context at the object, following the pointers in between and making the objects they lack.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAssignedRecord_a1ba4.h"
#include "base/UnkCloneHelpers.h"
#include "base/global/CRntVector.h"
#include "base/reflection.h"
#include "base/reflection/CPointerType.h"
#include "base/reflection/CType.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReadTypedValue.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkTU80.h"
#include "game/UnkTypedRefEntry_f29a0.h"
#include "types.h"

using base::global::CRntVector;
using base::reflection::CPointerType;
using base::reflection::CType;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

struct UnkUnit94Entry;
struct UnkUnit94Holder;

UnkReflTypedPtr fn_710009d6d0(const CType* type, u32 flags);
UnkUnit94Entry* fn_71000f0f38(UnkUnit94Holder* self, const CType* type);

static_assert(sizeof(UnkTypedRefEntry_f29a0) == 0xd8, "entry layout");

// The writer's context stack.
struct UnkPointerWriter_l0f2444 {
    u32 allocation_flags;
    u32 count;
    alignas(8) u8 storage[sizeof(UnkTypedRefEntry_f29a0)];

    UnkTypedRefEntry_f29a0* entries() { return reinterpret_cast<UnkTypedRefEntry_f29a0*>(storage); }
};

// A reflected value that owns what it holds.
struct UnkOwnedValue_l0f2444 : UnkReflValue {
    void Assign(const UnkOwnedValue_l0f2444& other) {
        fn_71000a1ba4(reinterpret_cast<UnkAssignedRecord_a1ba4*>(this),
                      reinterpret_cast<const UnkAssignedRecord_a1ba4*>(&other));
    }
    ~UnkOwnedValue_l0f2444() { fn_71000a1c60(this); }
};

// What every context of the writer has: the value being read and the context it belongs to.
struct UnkContextBase_l0f2444 {
    void* vtable;
    UnkReflValue value;  // 0x8
    UnkContextBase_l0f2444* parent;
};

// The context of an object, which may be made only once its constructor's arguments are read.
struct UnkPointerContext_l0f2444 : UnkContextBase_l0f2444 {
    UnkOwnedValue_l0f2444 constructor_owner;      // 0x28
    void* constructor;                            // 0x40
    CRntVector<UnkOwnedValue_l0f2444> arguments;  // 0x48
    u32 field_0x70;

    // Takes over the object that `other` has still to make.
    void TakeConstructor(UnkPointerContext_l0f2444& other) {
        constructor_owner.Assign(other.constructor_owner);
        constructor = other.constructor;
        arguments = static_cast<CRntVector<UnkOwnedValue_l0f2444>&&>(other.arguments);
        field_0x70 = other.field_0x70;
    }
};
static_assert(__builtin_offsetof(UnkPointerContext_l0f2444, field_0x70) == 0x70, "context layout");

// Sets the number of contexts: the ones dropped have their held storage destroyed, the ones added
// start empty.
static inline void SetCount(UnkPointerWriter_l0f2444* self, u32 count) {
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

// An object with its type, as the pointer types' accessors return and take it: UnkReflTypedPtr's layout, but copied
// type first, which this function's code follows more closely.
struct UnkPointerRef_l0f2444 {
    char* type;
    void* ptr;

    UnkPointerRef_l0f2444() {}
    UnkPointerRef_l0f2444(char* type, void* ptr) : type(type), ptr(ptr) {}
    UnkPointerRef_l0f2444(const CType* type, void* ptr)
        : type(const_cast<char*>(reinterpret_cast<const char*>(type))), ptr(ptr) {}
    UnkPointerRef_l0f2444(const UnkPointerRef_l0f2444& other) : type(other.type), ptr(other.ptr) {}
    UnkPointerRef_l0f2444& operator=(const UnkPointerRef_l0f2444& other) {
        type = other.type;
        ptr = other.ptr;
        return *this;
    }

    const CType* Type() const { return reinterpret_cast<const CType*>(type); }
    bool IsValid() const { return type && ptr; }
    // The object as its dynamic type.
    UnkPointerRef_l0f2444 Dynamic() const { return {fn_710009dcd8(type, ptr), ptr}; }
};

typedef UnkPointerRef_l0f2444 (*UnkGetPointee_l0f2444)(void* data);
typedef void (*UnkSetPointee_l0f2444)(void* data, const UnkPointerRef_l0f2444* object);
typedef UnkPointerRef_l0f2444 (*UnkMakeObject_l0f2444)(const CType* type, u32 flags);

// Where a reflected value's data is, with its type: inline when it fits in 8 bytes, else through `data`.
static inline UnkPointerRef_l0f2444 RefTo(UnkReflValue& value) {
    if (!value.type)
        return {static_cast<const CType*>(nullptr), nullptr};
    if (value.by_reference == 1 || value.type->m_size > 8)
        return {value.type, value.data};
    return {value.type, &value};
}

// `type` as a pointer type, or null when it is none.
static inline const CPointerType* AsPointerType(const CType* type) {
    if (!base::reflection::IsPointerType(type))
        return nullptr;
    return static_cast<const CPointerType*>(type);
}

// The object that the pointer `ref` names points to; empty when `ref` is not of the type `pointer`.
static inline UnkPointerRef_l0f2444 PointeeOf(const CPointerType* pointer, const UnkPointerRef_l0f2444& ref) {
    if (pointer->m_get && ref.type == reinterpret_cast<const char*>(pointer))
        return reinterpret_cast<UnkGetPointee_l0f2444>(pointer->m_get)(ref.ptr);
    UnkPointerRef_l0f2444 none;
    none.type = nullptr;
    none.ptr = nullptr;
    return none;
}

// Points the pointer that `ref` names at `object`.
static inline void SetPointee(const CPointerType* pointer, const UnkPointerRef_l0f2444& ref,
                              const UnkPointerRef_l0f2444& object) {
    if (ref.type == reinterpret_cast<const char*>(pointer) && pointer->m_set)
        reinterpret_cast<UnkSetPointee_l0f2444>(pointer->m_set)(ref.ptr, &object);
}

s32 fn_71000f2444(UnkReadTarget* target, const CType* pointer_type, const CType* dynamic_type, bool create) {
    auto* self = reinterpret_cast<UnkPointerWriter_l0f2444*>(target);
    auto* context = static_cast<UnkContextBase_l0f2444*>(self->entries()[self->count - 1].context);
    const CType* type;
    UnkPointerContext_l0f2444* child;
    if (dynamic_type) {
        type = dynamic_type;
        child = reinterpret_cast<UnkPointerContext_l0f2444*>(
            fn_71000f0f38(reinterpret_cast<UnkUnit94Holder*>(self), type));
        if (type == &base::reflection::TypeObject<void>::object) {
            SetCount(self, self->count - 1);
            return 2;
        }
    } else {
        type = fn_710009c640(reinterpret_cast<base::reflection::ReflectedObject*>(
            const_cast<CType*>(static_cast<const CPointerType*>(pointer_type)->m_pointee)));
        child = reinterpret_cast<UnkPointerContext_l0f2444*>(
            fn_71000f0f38(reinterpret_cast<UnkUnit94Holder*>(self), type));
    }

    auto* object_context = static_cast<UnkPointerContext_l0f2444*>(context);
    if (object_context->constructor) {
        child->TakeConstructor(*object_context);
        return 1;
    }

    if (context->value.type) {
        // Follows the pointer until it reaches an object of `type` or no pointer. With `create`, a pointer that owns
        // its object and has none of that type is given a new one.
        UnkPointerRef_l0f2444 value = RefTo(context->value);
        UnkPointerRef_l0f2444 object = value;
        const CType* current = value.Type();
        const CPointerType* pointer = AsPointerType(current);
        while (type != current && pointer) {
            UnkPointerRef_l0f2444 pointee = PointeeOf(pointer, object.Dynamic());
            if (create && !(pointee.Type() == type && pointee.IsValid())) {
                if (type->m_flags & 1) {
                    // An abstract type has no object to make.
                    object.type = nullptr;
                    object.ptr = nullptr;
                } else if (pointer->m_owned) {
                    SetPointee(pointer, value,
                               reinterpret_cast<UnkMakeObject_l0f2444>(&fn_710009d6d0)(type, self->allocation_flags));
                    pointee = PointeeOf(pointer, value);
                }
            }
            const UnkPointerRef_l0f2444 next = pointee;
            if (!next.IsValid())
                break;
            object = next;
            current = pointer->m_pointee;
            pointer = AsPointerType(current);
        }
        if (object.type) {
            UnkReflValue* child_value = &child->value;
            if (object.ptr) {
                fn_71000a1c60(child_value);
                fn_71000a18d4(child_value, object.Type(), object.ptr, true);
                return 1;
            }
        }
    }
    SetCount(self, self->count - 1);
    return 0;
}
