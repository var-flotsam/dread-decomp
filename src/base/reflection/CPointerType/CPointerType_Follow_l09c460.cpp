// Unit base::reflection::CPointerType: follows a typed pointer through its chain of pointer
// types until the target is not a pointer (or is null).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "game/UnkTU80.h"
#include <stdint.h>

#include "types.h"

using base::reflection::CClass;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypedPtr;

__attribute__((visibility("hidden"))) extern const CClass g_unk_7101d5ae10;

struct UnkPointerType;
typedef UnkReflTypedPtr (*UnkPointerDeref)(void* pointer);

// A pointer type's dereference function (+0xf0). The original reads the slot even when the
// descriptor is null, so it is read through an integer address (as in UnkReflResolve.cpp).
static inline UnkPointerDeref DerefOf(const UnkPointerType* type) {
    return *reinterpret_cast<const UnkPointerDeref*>(reinterpret_cast<uintptr_t>(type) + 0xf0);
}

static inline bool IsPointerType(const char* type) {
    const ReflectedObject* object = reinterpret_cast<const ReflectedObject*>(type);
    const CClass* cls = object->refl_GetDynamicClass();
    fn_710009bedc();
    return fn_710009d50c(cls, &g_unk_7101d5ae10);
}

static inline UnkReflTypedPtr NoPointee() {
    UnkReflTypedPtr none;
    none.type = nullptr;
    none.bits = 0;
    return none;
}

// What the pointer points to; nothing when its type has no dereference function.
static inline UnkReflTypedPtr Pointee(const UnkReflTypedPtr& pointer) {
    void* object = pointer.ptr;
    char* type = fn_710009dcd8(pointer.type, object);
    type = fn_710009dcd8(type, object);
    const char* pointerType = type && IsPointerType(type) ? type : nullptr;
    UnkPointerDeref deref = DerefOf(reinterpret_cast<const UnkPointerType*>(pointerType));
    if (!deref)
        return NoPointee();
    if (type == pointerType)
        return deref(object);
    return NoPointee();
}

static inline void Assign(UnkReflTypedPtr& to, const UnkReflTypedPtr& from) {
    if (&to != &from) {
        to.type = from.type;
        to.ptr = from.ptr;
    }
}

// CLEANUP(steering): offset-cast: the pointer type's dereference read at its offset
UnkReflTypedPtr fn_710009c460(const UnkReflTypedPtr& pointer) {
    UnkReflTypedPtr result;
    result.type = pointer.type;
    result.ptr = pointer.ptr;
    while (result.type && result.ptr && IsPointerType(result.type))
        Assign(result, Pointee(result));
    return result;
}
