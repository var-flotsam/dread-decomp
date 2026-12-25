// Unit 82 (base::reflection): assigns a typed pointer to a reflected value, converting into the
// value's storage when its type allows, else rebuilding it as a copy.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/global/CRntVector.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflValue;
using base::reflection::UnkTypedRef;

// The value's object: in its block when held by reference or larger than 8 bytes, else in the
// value itself.
static inline void* Storage(UnkReflValue* value, const CType* type) {
    if (!type)
        return nullptr;
    if (value->by_reference == 1 || type->m_size > 8)
        return value->data;
    return value;
}

// Converts the object into the value's storage (as fn_71000a1cc8 does).
static inline void AssignInPlace(UnkReflValue* value, const CType* type, void* object) {
    const CType* vt = value->type;
    UnkTypedRef dst;
    dst.type = vt;
    dst.ptr = Storage(value, vt);
    UnkTypedRef src;
    fn_71000a16e0(&src, type, object);
    fn_710009d7a8(vt, &dst, &src);
}

// Destroys the value's object if it owns one and leaves the value empty.
static inline void Reset(UnkReflValue* value) {
    if (const CType* old = value->type) {
        if (value->by_reference == 0) {
            if (old->m_size > 8) {
                old->m_destroy(value->data);
                GetDefaultAllocator()->Free(value->data);
            } else {
                old->m_destroy(value);
            }
        }
        value->type = nullptr;
    }
}

// Makes the value a copy of the object (as fn_71000a18d4 does).
static inline void InitCopy(UnkReflValue* out, const CType* type, const void* object) {
    if (!type)
        return;
    out->by_reference = 0;
    if (!type->m_copyConstruct)
        return;
    out->type = type;
    u64 size = type->m_size;
    if (size > 8) {
        void* block = GetDefaultAllocator()->Allocate(size, 8, out->alloc_flags);
        out->data = block;
        if (!block)
            return;
        type->m_copyConstruct(block, object);
    } else {
        type->m_copyConstruct(out, object);
    }
}

// Whether the value is not empty.
static inline bool HoldsObject(const UnkReflValue& value) {
    return value.type != nullptr;
}

// Whether the object of the value, which is not empty, is its own and one of `type` can be assigned to it.
static inline bool CanAssign(const UnkReflValue& value, const CType* type, const void* object) {
    if (!object || value.by_reference != 0)
        return false;
    if (value.type == type)
        return type->m_copyAssign != nullptr;
    return fn_710009d52c(type, value.type);
}

// Takes a copy of the object, in place or over a reset value.
static inline void Set(UnkReflValue* value, const CType* type, void* object, bool in_place) {
    if (in_place) {
        AssignInPlace(value, type, object);
    } else {
        Reset(value);
        InitCopy(value, type, object);
    }
}

UnkReflValue& fn_71000a1d34(UnkReflValue& self, const UnkTypedRef& ref) {
    const CType* type = ref.type;
    const bool in_place = HoldsObject(self) && CanAssign(self, type, ref.ptr);
    Set(&self, ref.type, ref.ptr, in_place);
    return self;
}
