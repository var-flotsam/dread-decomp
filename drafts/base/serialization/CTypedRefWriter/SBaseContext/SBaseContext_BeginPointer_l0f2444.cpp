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
using base::reflection::UnkTypedRef;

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
    UnkOwnedValue_l0f2444& operator=(const UnkOwnedValue_l0f2444& other) {
        fn_71000a1ba4(reinterpret_cast<UnkAssignedRecord_a1ba4*>(this),
                      reinterpret_cast<const UnkAssignedRecord_a1ba4*>(&other));
        return *this;
    }
    ~UnkOwnedValue_l0f2444() { fn_71000a1c60(this); }
};

// An object that is made once its constructor's arguments are read.
struct UnkPendingObject_l0f2444 {
    UnkOwnedValue_l0f2444 target;
    void* constructor;                            // 0x18
    CRntVector<UnkOwnedValue_l0f2444> arguments;  // 0x20
    u32 field_0x48;

    void Take(UnkPendingObject_l0f2444& other) {
        target = other.target;
        constructor = other.constructor;
        arguments = static_cast<CRntVector<UnkOwnedValue_l0f2444>&&>(other.arguments);
        field_0x48 = other.field_0x48;
    }
};

// What every context of the writer has: the value being read and the context it belongs to.
struct UnkContextBase_l0f2444 {
    void* vtable;
    UnkReflValue value;  // 0x8
    UnkContextBase_l0f2444* parent;
};

// The context of an object.
struct UnkPointerContext_l0f2444 : UnkContextBase_l0f2444 {
    UnkPendingObject_l0f2444 pending;  // 0x28
};
static_assert(__builtin_offsetof(UnkPointerContext_l0f2444, pending.field_0x48) == 0x70, "context layout");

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

// Where a reflected value's data is: inline when it fits in 8 bytes, else through `data`.
static inline void* ValueAddress(UnkReflValue& value) {
    if (value.by_reference == 1 || value.type->m_size > 8)
        return value.data;
    return &value;
}

// The object that the pointer of type `type` at `data` points to; empty when `type` is not `pointer`.
static inline UnkReflTypedPtr PointeeOf(const CType* pointer, const char* type, void* data) {
    if (type == reinterpret_cast<const char*>(pointer) && static_cast<const CPointerType*>(pointer)->m_get)
        return reinterpret_cast<UnkReflTypedPtr (*)(void*)>(static_cast<const CPointerType*>(pointer)->m_get)(data);
    UnkReflTypedPtr none;
    none.type = nullptr;
    none.ptr = nullptr;
    return none;
}

// Points the pointer of type `type` at `data` at `object`.
static inline void SetPointee(const CType* pointer, const char* type, void* data, const UnkReflTypedPtr& object) {
    if (type == reinterpret_cast<const char*>(pointer) && static_cast<const CPointerType*>(pointer)->m_set)
        reinterpret_cast<void (*)(void*, const UnkReflTypedPtr*)>(static_cast<const CPointerType*>(pointer)->m_set)(
            data, &object);
}

static inline void Assign(UnkReflTypedPtr& to, const UnkReflTypedPtr& from) {
    to.type = from.type;
    to.ptr = from.ptr;
}

// Follows the pointer value of type `value_type` at `data` until it reaches an object of `type` or no pointer. With
// `create`, a pointer that owns its object and has none of that type is given a new one.
static inline UnkReflTypedPtr FollowPointers(UnkPointerWriter_l0f2444* self, const CType* value_type, void* data,
                                             const CType* type, bool create) {
    char* value_name = const_cast<char*>(reinterpret_cast<const char*>(value_type));
    UnkReflTypedPtr object;
    object.type = value_name;
    object.ptr = data;
    const CType* pointer = value_type;
    bool is_pointer = base::reflection::IsPointerType(pointer);
    if (type != pointer && is_pointer && pointer) {
        do {
            UnkReflTypedPtr pointee = PointeeOf(pointer, fn_710009dcd8(object.type, object.ptr), object.ptr);
            if (create && !(pointee.type == reinterpret_cast<const char*>(type) && pointee.type && pointee.ptr)) {
                if (type->m_flags & 1) {
                    // An abstract type has no object to make.
                    object.type = nullptr;
                    object.ptr = nullptr;
                } else if (static_cast<const CPointerType*>(pointer)->m_owned) {
                    SetPointee(pointer, value_name, data, fn_710009d6d0(type, self->allocation_flags));
                    Assign(pointee, PointeeOf(pointer, value_name, data));
                }
            }
            if (!pointee.type || !pointee.ptr)
                break;
            Assign(object, pointee);
            pointer = static_cast<const CPointerType*>(pointer)->m_pointee;
            is_pointer = base::reflection::IsPointerType(pointer);
        } while (type != pointer && is_pointer && pointer);
    }
    return object;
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
    if (object_context->pending.constructor) {
        child->pending.Take(object_context->pending);
        return 1;
    }

    if (context->value.type) {
        UnkReflTypedPtr object =
            FollowPointers(self, context->value.type, ValueAddress(context->value), type, create);
        if (object.type && object.ptr) {
            UnkReflValue* child_value = &child->value;
            fn_71000a1c60(child_value);
            fn_71000a18d4(child_value, reinterpret_cast<const CType*>(object.type), object.ptr, true);
            return 1;
        }
    }
    SetCount(self, self->count - 1);
    return 0;
}
