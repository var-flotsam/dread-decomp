#pragma once

// Reading one value of a reflected type into the read target: the parts that the units' copies of the reader
// (each over its own value reader) share.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/UnkCloneHelpers.h"
#include "base/reflection.h"
#include "base/reflection/CClass.h"
#include "base/reflection/CPointerType.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReadObjectFields.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflObjectRead.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkTU80.h"
#include "types.h"

struct UnkTypedRefWriter_ovb0243;
const base::reflection::CType* fn_710009deb0(const base::reflection::CType* self);  // the type it is serialized as
// Starts the object a pointer points to: 0 on failure, 1 to read it, 2 to skip it.
s32 fn_71000f2444(UnkReadTarget* self, const base::reflection::CType* pointer_type,
                  const base::reflection::CType* dynamic_type, bool create);
bool fn_71000f29a0(UnkTypedRefWriter_ovb0243* self);
bool fn_71000f2a80(UnkTypedRefWriterPosView* self);
u32 fn_71000f2adc(char* p0);

namespace base::reflection {

// What the target's innermost entry reads into (UnkReadNode).
struct UnkReadNodeValue {
    void* vtable;
    UnkReflValue value;  // 0x8
};
static_assert(__builtin_offsetof(UnkReadNodeValue, value.type) == __builtin_offsetof(UnkReadNode, field_0x10));

// A reflected value that releases what it holds.
struct UnkScopedReflValue : UnkReflValue {
    UnkScopedReflValue() {
        data = nullptr;
        type = nullptr;
        alloc_flags = 2;
        by_reference = 1;
    }
    ~UnkScopedReflValue() { fn_71000a1c60(this); }
};

// Where the value's object is; null when it has none.
inline void* ValuePointer(UnkReflValue* value) {
    if (!value->type)
        return nullptr;
    return const_cast<void*>(refl_ArgValue<void>(value));
}

// The value the target is reading into; null when it has none.
inline UnkTypedRef CurrentValue(UnkReadTarget* target) {
    if (target->count == 0)
        return {nullptr, nullptr};
    UnkReadEntry* end = target->entries + target->count;
    UnkReflValue* value = &reinterpret_cast<UnkReadNodeValue*>(end[-1].field_0x0)->value;
    return {value->type, ValuePointer(value)};
}

// The object at `ptr` as its dynamic type.
inline UnkTypedRef DynamicRef(const CType* type, void* ptr) {
    char* dynamic = fn_710009dcd8(const_cast<char*>(reinterpret_cast<const char*>(type)), ptr);
    return {reinterpret_cast<const CType*>(dynamic), ptr};
}

// Assigns `value` to `dst`, converting it to dst's type.
inline bool AssignConverted(UnkTypedRef* dst, const UnkTypedRef* value) {
    const CType* type = dst->type;
    UnkTypedRef src;
    fn_71000a174c(&src, value);
    return fn_710009d7a8(type, dst, &src);
}

inline bool IsClassType(const CType* type) {
    return fn_710009d50c(reinterpret_cast<const ReflectedObject*>(type)->refl_GetDynamicClass(),
                         reinterpret_cast<const CType*>(fn_7100096100()));
}

inline bool IsCollectionType(const CType* type) {
    return fn_710009d50c(reinterpret_cast<const ReflectedObject*>(type)->refl_GetDynamicClass(),
                         reinterpret_cast<const CType*>(fn_71000986d0()));
}

// The type a value is read as: its dynamic type's, or its declared type's, serialization type.
inline const CType* SerializedType(const CType* declared, const CType* dynamic_type) {
    return fn_710009deb0(dynamic_type ? dynamic_type
                                      : fn_710009c640(reinterpret_cast<ReflectedObject*>(const_cast<CType*>(declared))));
}

// What a pointer's object is read as: the type of the object the target made, else the pointer's own pointee.
inline const CType* PointeeType(UnkReadTarget* target, const CType* pointer_type) {
    const CType* type = CurrentValue(target).type;
    return type ? type : static_cast<const CPointerType*>(pointer_type)->m_pointee;
}

inline s32 EndPointer(UnkReadTarget* target, const CType* pointer_type) {
    return reinterpret_cast<s32 (*)(UnkReadTarget*, const CType*)>(&fn_71000f29a0)(target, pointer_type);
}

inline s32 EndValue(UnkReadTarget* target, const CType* type) {
    return reinterpret_cast<s32 (*)(UnkReadTarget*, const CType*)>(&fn_71000f2adc)(target, type);
}

}  // namespace base::reflection
