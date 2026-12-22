// Unit 72 of tools/tu_map.py (base::reflection::CClass's unit): copies the default argument values held at
// +0xc0 and puts each given value, in order, into the next empty slot of the copy. Names and layouts are
// placeholders.
#include "base/UnkReflValueElem_7100095acc.h"
#include "base/global/CRntVector.h"
#include "base/reflection.h"
#include "base/reflection/CType.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflValue;

using UnkReflValueVector_7100095acc = base::global::CRntVector<UnkReflValueElem_7100095acc>;

void fn_7100095acc(UnkReflValueVector_7100095acc* self, const UnkReflValueVector_7100095acc* other);
struct Unk1_7100095ff4;
void fn_7100095ff4(Unk1_7100095ff4* self, u32 count);

// An array of reflected values (the layout of CRntVector), copied and resized out of line.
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

    UnkReflValueElem_7100095acc& GrowAt(u32 index) {
        if (grow_on_access && count <= index) {
            if (capacity <= index && step != 0) {
                u32 grown = (index / step + 1) * step;
                reinterpret_cast<UnkReflValueVector_7100095acc*>(this)->Reserve(grown);
            }
            fn_7100095ff4(reinterpret_cast<Unk1_7100095ff4*>(this), index + 1);
        }
        return data[index];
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

// A copy of a reflected value, destroyed with its scope.
struct UnkReflValueCopy_958c8 {
    UnkReflValue value;

    explicit UnkReflValueCopy_958c8(const UnkReflValue& src) {
        value.data = nullptr;
        value.type = nullptr;
        value.kind = src.kind;
        const CType* type = src.type;
        const void* object = nullptr;
        if (type)
            object = src.by_reference == 1 || type->m_size > 8 ? src.data : &src;
        fn_71000a18d4(&value, type, object, src.by_reference);
    }
    ~UnkReflValueCopy_958c8() { fn_71000a1c60(&value); }
};

UnkReflValueList_958c8 fn_71000958c8(const UnkReflOwner_958c8* self, const UnkReflValueSpan_958c8* args) {
    UnkReflValueList_958c8 result(self->field_0xc0);
    if (args->count == 0)
        return result;
    u64 given = 0;
    for (u64 slot = 0; slot < result.count; ++slot) {
        if (result.data[slot].value.type)
            continue;
        UnkReflValueCopy_958c8 value(args->data[given]);
        fn_71000a1ba4(reinterpret_cast<UnkAssignedRecord_a1ba4*>(&result.GrowAt(slot).value),
                      reinterpret_cast<const UnkAssignedRecord_a1ba4*>(&value.value));
        if (++given >= args->count)
            break;
    }
    return result;
}
