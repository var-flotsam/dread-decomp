// CLogicCamera's unit (tools/tu_map.py unit 2655): the counted weak reference to the logic camera that a
// reflected property value holds, directly or through a pointer. Names and layouts are placeholders.
#include "base/UnkCloneHelpers.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;
using base::reflection::UnkTypedRef;

// A reflected property read of `member`: the value, then 0x18 bytes the read zeroes.
struct UnkReflReadResult {
    UnkReflValue value;
    u8 unk_0x18[0x18];
};
static_assert(sizeof(UnkReflReadResult) == 0x30, "UnkReflReadResult layout");
UnkReflReadResult fn_7100ad7cc0(void* member);

// CLogicCamera's class (initialised by CLogicCamera::refl_GetClass).
extern char g_unk_71729fe020[] __attribute__((visibility("hidden")));

namespace {

// Destroys the reflected value when the function returns.
struct ValueGuard {
    UnkReflValue* value;
    ~ValueGuard() { fn_71000a1c60(value); }
};

}  // namespace

// A pointer type's descriptor as far as this reads it: the function that follows a pointer, at
// +0xf0. The slot is read even when the descriptor is not a pointer type (through a null
// descriptor), so it is read through an integer address.
struct UnkPointerType;
typedef UnkReflTypedPtr (*UnkPointerDeref)(void* pointer);

static inline UnkPointerDeref DerefOf(const UnkPointerType* type) {
    return *reinterpret_cast<const UnkPointerDeref*>(reinterpret_cast<u64>(type) + 0xf0);
}

static inline bool IsKindOf(const CType* type, const base::reflection::CClass* (*cls)()) {
    return fn_710009d50c(reinterpret_cast<const ReflectedObject*>(type)->refl_GetDynamicClass(), cls());
}

// The address of a reflected value's object: inline when it fits in 8 bytes, else through
// field_0x0; null for an empty value.
static inline void* ValueAddress(UnkReflValue* value) {
    if (!value->type)
        return nullptr;
    return value->by_reference == 1 || value->type->m_size > 8 ? value->data : value;
}

static inline UnkReflTypedPtr NoPointee() {
    UnkReflTypedPtr none;
    none.type = nullptr;
    none.bits = 0;
    return none;
}

// What the pointer `p` points to; nothing when its type is not a pointer type with a deref function.
static inline UnkReflTypedPtr Pointee(const UnkTypedRef& p) {
    const CType* type = p.type;
    const UnkPointerType* pt =
        type && IsKindOf(type, fn_710009bedc) ? reinterpret_cast<const UnkPointerType*>(type) : nullptr;
    UnkPointerDeref deref = DerefOf(pt);
    return deref && reinterpret_cast<const UnkPointerType*>(p.type) == pt ? deref(p.ptr) : NoPointee();
}

UnkRefPtr fn_7101052a30(void* member) {
    UnkReflReadResult read = fn_7100ad7cc0(member);
    UnkReflValue& value = read.value;
    ValueGuard guard = {&value};
    WeakHandle* handle = nullptr;
    if (value.type) {
        UnkWeakTarget* camera;
        bool is_pointer = IsKindOf(value.type, fn_710009bedc);
        const CType* value_type = value.type;
        if (is_pointer) {
            UnkTypedRef pointer;
            pointer.type = value_type;
            pointer.ptr = ValueAddress(&value);
            UnkReflTypedPtr pointee = Pointee(pointer);
            char* type = fn_710009dcd8(pointee.type, pointee.ptr);
            fn_7101050878();
            bool is_camera = fn_710009d50c(reinterpret_cast<const CType*>(type),
                                           reinterpret_cast<const CType*>(g_unk_71729fe020));
            camera = is_camera ? static_cast<UnkWeakTarget*>(pointee.ptr) : nullptr;
        } else {
            fn_7101050878();
            fn_710009d50c(value_type, reinterpret_cast<const CType*>(g_unk_71729fe020));
            camera = static_cast<UnkWeakTarget*>(ValueAddress(&value));
        }
        handle = GetWeakHandle(camera);
    }
    UnkRefPtr result;
    result.ptr = handle;
    if (handle && ++handle->ref_count == 0)
        handle->vf_0x10();
    return result;
}
