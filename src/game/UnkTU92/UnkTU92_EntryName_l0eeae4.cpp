// Unit 92 (the listing of a reflected object's values): hands the current entry's name to the caller's reference,
// "Root" for the entry without a parent, else the parent's key or its field name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/UnkNoArg.h"
#include "base/reflection.h"
#include "base/reflection/CPointerType.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkListEntry_b0236.h"
#include "game/UnkTU92.h"
#include "types.h"

using base::reflection::CPointerType;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;
using base::reflection::UnkTypedRef;


UnkReflTypedPtr fn_71000eee7c(const UnkReflTypedPtr* obj, const u64* key);

// The object a reflected pointer value points to, with its type; empty when the type is no pointer type.
inline UnkReflTypedPtr PointeeOf(const CType* type, void* data) {
    const CPointerType* ptr_type =
        type && fn_710009d50c(reinterpret_cast<const ReflectedObject*>(type)->refl_GetDynamicClass(), fn_710009bedc()) ? static_cast<const CPointerType*>(type)
                                                                              : nullptr;
    if (ptr_type->m_get && ptr_type == type)
        return reinterpret_cast<UnkReflTypedPtr (*)(void*)>(ptr_type->m_get)(data);
    UnkReflTypedPtr none;
    none.ptr = nullptr;
    none.type = nullptr;
    return none;
}

// The string id a reflected pointer value points to, or null.
inline void* StrIdPointee(const CType* type, void* data) {
    UnkReflTypedPtr ref = PointeeOf(type, data);
    if (ref.type && fn_710009d50c(reinterpret_cast<const CType*>(ref.type), &g_type_base_reflection_CVariable))
        return ref.ptr;
    return nullptr;
}

// The key field of an associative collection's entry.
inline UnkReflTypedPtr KeyFieldOf(const UnkTypedRef* entry) {
    u64 key = base::reflection::KeyFieldName().data->Key();
    return fn_71000eee7c(reinterpret_cast<const UnkReflTypedPtr*>(entry), &key);
}

bool fn_71000eeae4(UnkNoArg, UnkListEntry_b0236* entry, UnkTypedRef* out) {
    UnkListEntry_b0236* parent = reinterpret_cast<UnkListEntry_b0236*>(entry->field_0x60);
    if (!parent) {
        static base::global::CStrId s_root("Root", true);
        const CType* t = out->type;
        UnkTypedRef src;
        src.type = base::reflection::ValueType<base::global::CStrId>();
        src.ptr = &s_root;
        fn_710009d7a8(t, out, &src);
        return true;
    }
    UnkReflValue& value = parent->field_0x30;
    const CType* type = value.type;
    void* data = nullptr;
    if (type)
        data = value.by_reference == 1 || type->m_size > 8 ? value.data : &value;
    if (parent->kind == 0) {
        void* name = StrIdPointee(type, data);
        const CType* t = out->type;
        UnkTypedRef src;
        src.type = base::reflection::ValueType<base::global::CStrId>();
        src.ptr = name;
        fn_710009d7a8(t, out, &src);
        return true;
    }
    UnkReflTypedPtr ref = PointeeOf(type, data);
    char* ref_type = ref.type;
    void* p = ref.ptr;
    UnkTypedRef obj;
    obj.type = reinterpret_cast<const CType*>(fn_710009dcd8(fn_710009dcd8(ref_type, p), p));
    obj.ptr = p;
    UnkReflTypedPtr found = KeyFieldOf(&obj);
    UnkTypedRef src;
    fn_71000a16e0(&src, reinterpret_cast<const CType*>(found.type), found.ptr);
    fn_710009d7a8(out->type, out, &src);
    return true;
}
