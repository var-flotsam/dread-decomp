// Unit 82 (base::reflection): assigns a typed pointer to a reflected value, converting into the
// value's storage when its type allows, else rebuilding it as a copy. Names and layouts are placeholders.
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
        void* block = GetDefaultAllocator()->Allocate(size, 8, out->kind);
        out->data = block;
        if (!block)
            return;
        type->m_copyConstruct(block, object);
    } else {
        type->m_copyConstruct(out, object);
    }
}

UnkReflValue* fn_71000a1d34(UnkReflValue* self, const UnkTypedRef& ref) {
    const CType* current = self->type;
    if (current && ref.ptr && self->by_reference == 0 &&
        (current == ref.type ? ref.type->m_copyAssign != nullptr : fn_710009d52c(ref.type, current))) {
        AssignInPlace(self, ref.type, ref.ptr);
    } else {
        Reset(self);
        InitCopy(self, ref.type, ref.ptr);
    }
    return self;
}
