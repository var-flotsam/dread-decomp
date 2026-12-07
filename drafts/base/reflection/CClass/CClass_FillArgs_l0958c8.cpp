// Unit 72 of tools/tu_map.py (base::reflection::CClass's unit): copies the default argument values held at
// +0xc0 and puts each given value, in order, into the next empty slot of the copy. Names and layouts are
// placeholders.
#include "base/UnkReflValueElem_7100095acc.h"
#include "base/global/CRntVector.h"
#include "base/reflection.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflValue;

using UnkReflValueVector_7100095acc = base::global::CRntVector<UnkReflValueElem_7100095acc>;

void fn_7100095acc(UnkReflValueVector_7100095acc* self, const UnkReflValueVector_7100095acc* other);
struct Unk1_7100095ff4;
void fn_7100095ff4(Unk1_7100095ff4* self, u32 count);

// An array of reflected values, copied out of line (fn_7100095acc).
struct UnkReflValueList_958c8 {
    UnkReflValueElem_7100095acc* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;
    u32 flags;
    base::IAllocator* allocator;

    UnkReflValueList_958c8(const UnkReflValueList_958c8& other) {
        fn_7100095acc(reinterpret_cast<UnkReflValueVector_7100095acc*>(this),
                      reinterpret_cast<const UnkReflValueVector_7100095acc*>(&other));
    }
};
static_assert(sizeof(UnkReflValueList_958c8) == 0x28, "UnkReflValueList_958c8 layout");

// The values given: a pointer and a count.
struct UnkReflValueSpan_958c8 {
    const UnkReflValue* data;
    u64 count;
};

struct UnkReflOwner_958c8 {
    u8 pad_0x0[0xc0];
    UnkReflValueList_958c8 field_0xc0;  // 0xc0
};

// A copy of `src`, holding its own copy of the value.
inline void CopyReflValue(UnkReflValue* out, const UnkReflValue* src) {
    out->data = nullptr;
    out->type = nullptr;
    out->kind = src->kind;
    const CType* type = src->type;
    const void* value = nullptr;
    if (type)
        value = src->by_reference == 1 || type->m_size > 8 ? src->data : src;
    fn_71000a18d4(out, type, value, src->by_reference);
}

UnkReflValueList_958c8 fn_71000958c8(const UnkReflOwner_958c8* self, const UnkReflValueSpan_958c8* args) {
    UnkReflValueList_958c8 result(self->field_0xc0);
    if (args->count == 0 || result.count == 0)
        return result;
    u64 slot = 0;
    for (u64 i = 0;; ++i, ++slot) {
        while (result.data[slot].value.type != nullptr) {
            if (++slot >= result.count)
                return result;
        }
        UnkReflValue value;
        CopyReflValue(&value, &args->data[i]);
        if (result.grow_on_access && result.count <= slot) {
            u32 cap = result.capacity;
            if (cap <= slot && result.step != 0) {
                u32 grown = ((u32)slot / result.step + 1) * result.step;
                if (cap < grown) {
                    auto* p = static_cast<UnkReflValueElem_7100095acc*>(result.allocator->Allocate(
                        (u64)grown * sizeof(UnkReflValueElem_7100095acc), 8, result.flags));
                    UnkReflValueElem_7100095acc* src = result.data;
                    if (src) {
                        UnkReflValueElem_7100095acc* dst = p;
                        for (u32 n = 0; n < result.count; ++n, ++dst, ++src) {
                            fn_71000a179c(&dst->value, &src->value);
                            fn_71000a1c60(&src->value);
                        }
                        result.allocator->Free(result.data);
                    }
                    result.data = p;
                    result.capacity = grown;
                }
            }
            fn_7100095ff4(reinterpret_cast<Unk1_7100095ff4*>(&result), (u32)slot + 1);
        }
        UnkReflValueElem_7100095acc& dst = result.data[slot];
        fn_71000a1ba4(reinterpret_cast<UnkAssignedRecord_a1ba4*>(&dst.value),
                      reinterpret_cast<const UnkAssignedRecord_a1ba4*>(&value));
        fn_71000a1c60(&value);
        if (i + 1 >= args->count || slot + 1 >= result.count)
            return result;
    }
}
