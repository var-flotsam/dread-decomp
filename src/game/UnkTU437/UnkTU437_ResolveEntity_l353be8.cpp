// Unit 437 (aim component's unit): resolves a reflected path to the entity it names, directly or through a
// pointer value, and returns a counted reference to its weak handle (null when there is none).
// Names and layouts are placeholders.
#include "base/UnkCloneHelpers.h"
#include "base/UnkResolvedValue.h"
#include "base/reflection/CPointerType.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkTU437.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::reflection::CPointerType;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;
using base::reflection::UnkTypedRef;

struct UnkReflPath_ovb0106;
UnkResolvedValue fn_7100ad7cc0(UnkReflPath_ovb0106* path);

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

base::UnkRefPtrMember fn_7100353be8(void* self) {
    UnkResolvedValue resolved = fn_7100ad7cc0(static_cast<UnkReflPath_ovb0106*>(self));
    UnkReflValue& value = resolved.value;
    base::UnkRefPtrMember result;
    if (value.type) {
        UnkWeakTarget* entity;
        if (IsPointerType(value.type)) {
            const CType* type = value.type;
            void* data = DataOf(value);
            UnkTypedRef ref = {type, data};
            UnkReflTypedPtr pointee = PointeeOf(ref);
            char* pointee_type = pointee.type;
            void* object = pointee.ptr;
            // The kind test's result is unused, here and below.
            fn_710009d50c(reinterpret_cast<const CType*>(fn_710009dcd8(pointee_type, object)), fn_7100d70c20());
            entity = static_cast<UnkWeakTarget*>(object);
        } else {
            fn_710009d50c(value.type, fn_7100d70c20());
            entity = static_cast<UnkWeakTarget*>(DataOf(value));
        }
        if (WeakHandle* handle = GetWeakHandle(entity)) {
            HeldHandle held(handle);
            result.ptr = reinterpret_cast<base::RefCounted*>(handle);
            ++handle->ref_count;
            return result;
        }
    }
    result.ptr = nullptr;
    return result;
}
