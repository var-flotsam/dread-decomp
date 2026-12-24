#pragma once

// A reflected value returned by a property read: base::reflection::CTypedValue (base/reflection/CTypedValue.h),
// and the helpers over it, by address.
//
// Names, layouts and comments in this file: (checked #1411)

#include "base/UnkCollectionIter.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/CTypedValue.h"
#include "types.h"

namespace base::reflection {

class CType;

// The older name of CTypedValue, which these sources still use.
using UnkReflValue = CTypedValue;

}  // namespace base::reflection

void fn_71000a18d4(base::reflection::UnkReflValue* out, const base::reflection::CType* type, const void* value,
                   u32 by_ref);
// Makes the value a default-constructed value of `type`, destroying the old one first
// (src/base/reflection/fn_71000a18d4.cpp).
void fn_71000a2014(base::reflection::UnkReflValue* value, const base::reflection::CType* type);
// The value as a `to`: a copy that keeps its own type when that type is or derives from `to`, else a `to`
// filled by the registered conversion, or an empty value when there is none (fn_710009da40 on a reference to
// it; src/base/reflection/UnkUnit82/UnkReflValueForward_b48.cpp).
base::reflection::UnkReflValue ConvertReflValueToType(const base::reflection::UnkReflValue* self,
                                             const base::reflection::CType* to);

namespace base::reflection {

template <class Tag>
struct UnkFieldTraits;  // type(): the value's type descriptor

// Reads the T at `Offset` in the object `obj` points to at +8 and returns it as a reflected
// value (fn_71002bbee8 and its relatives; the first parameter is unused).
template <class Tag, class T, u32 Offset>
UnkReflValue refl_GetFieldValue(void*, char* obj) {
    T value = *reinterpret_cast<T*>(*reinterpret_cast<char**>(obj + 8) + Offset);
    const CType* type = UnkFieldTraits<Tag>::type();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &value, false);
    return r;
}

// Returns the element of the iterator value `obj` points to at +8 as a reflected value, by
// reference (fn_71000cd908 and its copies; the first parameter is unused).
template <class Tag, class T>
UnkReflValue refl_GetIterElementValue(void*, char* obj) {
    auto* v = *reinterpret_cast<UnkIterValue<T>**>(obj + 8);
    T* element = &v->Element();
    const CType* type = UnkFieldTraits<Tag>::type();
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    fn_71000a18d4(&r, type, element, true);
    return r;
}

// The same for a polymorphic element, described by its dynamic class (fn_71004b21f8 and its
// copies).
template <class Tag, class T>
UnkReflValue refl_GetIterElementDynValue(void*, char* obj) {
    auto* v = *reinterpret_cast<UnkIterValue<T>**>(obj + 8);
    T* element = &v->Element();
    const CType* type = reinterpret_cast<ReflectedObject*>(element)->refl_GetDynamicClass();
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    fn_71000a18d4(&r, type, element, true);
    return r;
}

// Copy-assigns the string id at `Offset` in the object `obj` points to at +8 from the first
// argument, and returns an empty value (fn_71002ee040 and its relatives).
template <class Tag, u32 Offset>
UnkReflValue refl_SetFieldStrId(void*, char* obj, UnkReflValue* const* args) {
    UnkReflValue* arg = args[0];
    char* target = *reinterpret_cast<char**>(obj + 8);
    const global::CStrId* value = arg->by_reference == 1 || arg->type->m_size > 8
                                      ? static_cast<const global::CStrId*>(arg->data)
                                      : reinterpret_cast<const global::CStrId*>(arg);
    *reinterpret_cast<global::CStrId*>(target + Offset) = *value;
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    r.by_reference = 1;
    return r;
}

// The same for a trivially copyable T (fn_71002bbf34 and its copies).
template <class Tag, class T, u32 Offset>
UnkReflValue refl_SetFieldValue(void*, char* obj, UnkReflValue* const* args) {
    char* target = *reinterpret_cast<char**>(obj + 8);
    UnkReflValue* arg = args[0];
    const T* value = arg->by_reference == 1 || arg->type->m_size > 8
                         ? static_cast<const T*>(arg->data)
                         : reinterpret_cast<const T*>(arg);
    *reinterpret_cast<T*>(target + Offset) = *value;
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    r.by_reference = 1;
    return r;
}

// The value of a setter's argument: through `data` when it is held by reference or larger than 8 bytes, else
// in place.
template <class T>
inline const T* refl_ArgValue(UnkReflValue* arg) {
    return arg->by_reference == 1 || arg->type->m_size > 8
               ? static_cast<const T*>(arg->data)
               : reinterpret_cast<const T*>(arg);
}

// The empty value a setter returns.
inline UnkReflValue refl_EmptyValue() {
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    r.by_reference = 1;
    return r;
}

// target(): the music manager, or null (setters below).
template <class Tag>
struct UnkSetterTraits;

}  // namespace base::reflection

void fn_7100fdd2b4(char* target, const u64* path_hash, f32 value);

namespace base::reflection {

// Writes the f32 at `Offset` (a music volume override), raised to at least 0.0001, then, when there is a
// music manager, has fn_7100fdd2b4 give that value to every active music entry whose file path's 64-bit hash
// is `PathHash` (fn_710101a504 and its copies).
template <class Tag, u32 Offset, u64 PathHash>
UnkReflValue refl_SetMusicVolumeOverride(void*, char* obj, UnkReflValue* const* args) {
    char* target = *reinterpret_cast<char**>(obj + 8);
    f32 v = *refl_ArgValue<f32>(args[0]);
    v = v < 0.0001f ? 0.0001f : v;
    *reinterpret_cast<f32*>(target + Offset) = v;
    if (char* s = UnkSetterTraits<Tag>::target()) {
        u64 path_hash = PathHash;
        fn_7100fdd2b4(s, &path_hash, v);
    }
    return refl_EmptyValue();
}

// Writes the T at `Offset`, then calls apply() (fn_7100f5bd64 and its copies).
template <class Tag, class T, u32 Offset>
UnkReflValue refl_SetFieldApply(void*, char* obj, UnkReflValue* const* args) {
    char* target = *reinterpret_cast<char**>(obj + 8);
    *reinterpret_cast<T*>(target + Offset) = *refl_ArgValue<T>(args[0]);
    UnkSetterTraits<Tag>::apply();
    return refl_EmptyValue();
}

}  // namespace base::reflection
