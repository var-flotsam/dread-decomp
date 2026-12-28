// CBatalloonAIComponent's unit: resolves a reflected path to the spawn point it names, directly or
// through a pointer value, and returns a counted reference to its weak handle (null when there is none).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/UnkResolvedValue.h"
#include "base/reflection/CPointerType.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CBatalloonAIComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::reflection::CPointerType;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;
using base::reflection::UnkTypedRef;

// A counted reference to a weak handle; assigning another one refers to the handle of its target.
struct UnkRef_c3 {
    WeakHandle* ptr;

    // CLEANUP(steering): inlining: the reference assignment the original has inline
    __attribute__((always_inline)) UnkRef_c3& operator=(const UnkRef_c3& other) {
        if (this != &other)
            CopyWeakRef(&ptr, other.ptr);
        return *this;
    }
    ~UnkRef_c3() {
        if (ptr && --ptr->ref_count == 0)
            ptr->vf_0x10();
    }
};


namespace {

// A reference to a handle that is known to exist, released at the end of its scope.
struct HeldHandle {
    WeakHandle* ptr;

    explicit HeldHandle(WeakHandle* handle) : ptr(handle) { ++ptr->ref_count; }
    ~HeldHandle() {
        if (--ptr->ref_count == 0)
            ptr->vf_0x10();
    }
};

}  // namespace

// The address of the value: inline when it fits in 8 bytes, else through data.
static inline void* DataOf(UnkReflValue& value) {
    const CType* type = value.type;
    if (!type)
        return nullptr;
    return value.by_reference == 1 || type->m_size > 8 ? value.data : &value.data;
}

static inline bool IsPointerType(const CType* type) {
    return fn_710009d50c(reinterpret_cast<const ReflectedObject*>(type)->refl_GetDynamicClass(), fn_710009bedc());
}

// The object a reflected pointer points to, with its type; empty when the type cannot be read through.
inline UnkReflTypedPtr PointeeOf(const UnkTypedRef& ref) {
    const CType* type = ref.type;
    void* data = ref.ptr;
    const CPointerType* pointer = nullptr;
    if (type && IsPointerType(type))
        pointer = static_cast<const CPointerType*>(type);
    base::reflection::SlotFn get = pointer->m_get;
    if (get && type == pointer)
        return reinterpret_cast<UnkReflTypedPtr (*)(void*)>(get)(data);
    UnkReflTypedPtr none;
    none.ptr = nullptr;
    none.type = nullptr;
    return none;
}

UnkRef_c3 fn_71003df480(void* key) {
    UnkResolvedValue resolved = fn_7100ad7cc0(static_cast<UnkReflPath_ovb0106*>(key));
    UnkReflValue& value = resolved.value;
    UnkRef_c3 result;
    if (value.type) {
        UnkWeakTarget* spawn_point;
        if (IsPointerType(value.type)) {
            const CType* type = value.type;
            void* data = DataOf(value);
            UnkTypedRef ref = {type, data};
            UnkReflTypedPtr pointee = PointeeOf(ref);
            char* pointee_type = pointee.type;
            void* object = pointee.ptr;
            const CType* object_type = reinterpret_cast<const CType*>(fn_710009dcd8(pointee_type, object));
            spawn_point =
                fn_710009d50c(object_type, fn_7101123918()) ? static_cast<UnkWeakTarget*>(object) : nullptr;
        } else {
            // The kind test's result is unused.
            fn_710009d50c(value.type, fn_7101123918());
            spawn_point = static_cast<UnkWeakTarget*>(DataOf(value));
        }
        if (WeakHandle* handle = GetWeakHandle(spawn_point)) {
            HeldHandle held(handle);
            result.ptr = handle;
            ++handle->ref_count;
            return result;
        }
    }
    result.ptr = nullptr;
    return result;
}
