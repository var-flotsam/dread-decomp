// CLogicCamera's unit (tools/tu_map.py unit 2655): the counted weak reference to the logic camera that a
// reflected property value holds, directly or through a pointer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/UnkCloneHelpers.h"
#include "base/UnkResolvedValue.h"
#include "base/reflection/CPointerType.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game_s2/WeakHandle.h"

using namespace base::reflection;

// CLogicCamera's class (initialised by CLogicCamera::refl_GetClass).
extern char g_unk_71729fe020[] __attribute__((visibility("hidden")));

struct UnkCountedCamera_ovb0070 : base::RefCounted {
    void* field_0x10;
};

struct UnkCameraRef_ovb0070 {
    UnkCountedCamera_ovb0070* ptr;
    ~UnkCameraRef_ovb0070() {
        if (ptr && --ptr->ref_count == 0)
            ptr->Delete();
    }
};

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
    SlotFn get = pointer->m_get;
    if (get && type == pointer)
        return reinterpret_cast<UnkReflTypedPtr (*)(void*)>(get)(data);
    UnkReflTypedPtr none;
    none.ptr = nullptr;
    none.type = nullptr;
    return none;
}

// The reference to the object the reflected value `member` reads as (a logic camera, directly or through
// a pointer), or null.
UnkCameraRef_ovb0070 fn_7101052a30(void* member) {
    UnkResolvedValue read = fn_7100ad7cc0(static_cast<UnkReflPath_ovb0106*>(member));
    UnkReflValue& value = read.value;
    if (value.type) {
        UnkWeakTarget* object;
        if (IsPointerType(value.type)) {
            const CType* type = value.type;
            void* data = DataOf(value);
            UnkTypedRef ref = {type, data};
            UnkReflTypedPtr pointee = PointeeOf(ref);
            char* pointee_type = pointee.type;
            void* target = pointee.ptr;
            const CType* target_type = reinterpret_cast<const CType*>(fn_710009dcd8(pointee_type, target));
            fn_7101050878();
            const bool is_camera = fn_710009d50c(target_type, reinterpret_cast<const CType*>(g_unk_71729fe020));
            object = is_camera ? static_cast<UnkWeakTarget*>(target) : nullptr;
        } else {
            const CType* type = value.type;
            // The kind test's result is unused.
            fn_7101050878();
            fn_710009d50c(type, reinterpret_cast<const CType*>(g_unk_71729fe020));
            object = static_cast<UnkWeakTarget*>(DataOf(value));
        }
        if (WeakHandle* handle = GetWeakHandle(object)) {
            UnkCountedCamera_ovb0070* counted = reinterpret_cast<UnkCountedCamera_ovb0070*>(handle);
            UnkCameraRef_ovb0070 held = {counted};
            ++counted->ref_count;
            UnkCameraRef_ovb0070 result = {counted};
            ++counted->ref_count;
            return result;
        }
    }
    return UnkCameraRef_ovb0070{nullptr};
}
