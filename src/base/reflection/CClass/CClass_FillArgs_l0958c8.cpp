// Unit 72 of tools/tu_map.py (base::reflection::CClass's unit): the values a reflected function is called
// with: a copy of its parameters' defaults, with each given value put, in order, into the next empty slot.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkReflValueElem_7100095acc.h"
#include "base/global/CRntVector.h"
#include "base/reflection.h"
#include "base/reflection/CType.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflValue;

namespace base::global {
// The array's copy constructor, out of line (src/base/reflection/UnkReflValueVectorCopy.cpp).
template <> CRntVector<UnkReflValueElem_7100095acc>::CRntVector(const CRntVector<UnkReflValueElem_7100095acc>& other);  // fn_7100095acc
}  // namespace base::global

struct Unk1_7100095ff4;
void fn_7100095ff4(Unk1_7100095ff4* self, u32 count);  // resizes the array

// An object and its type, as the callee receives it.
struct UnkTypedRef_l095774 {
    const base::reflection::CType* type;
    const void* object;
};

// The call's arguments: an array of values and its length.
struct UnkReflArgs_l095774 {
    UnkReflValueElem_7100095acc* data;
    u64 count;
};

// The values the call is made with; freed when done.
struct UnkReflValueList_l095774 : base::global::CRntVector<UnkReflValueElem_7100095acc> {
    ~UnkReflValueList_l095774() { Free(); }
};

// What the function calls.
struct UnkReflInvoker_l095774 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkReflValue Invoke(const UnkTypedRef_l095774* target, const UnkReflArgs_l095774& args, u32 flags);
};

struct UnkReflFunctionEx_l095774 {
    u8 pad_0x0[0xb8];
    UnkReflInvoker_l095774* invoker;                                  // 0xb8
    base::global::CRntVector<UnkReflValueElem_7100095acc> params;     // 0xc0
    UnkReflValue bound;                                               // 0xe8
    base::global::CRntVector<void*> words;                            // 0x100
};
static_assert(__builtin_offsetof(UnkReflFunctionEx_l095774, words) == 0x100, "");

// A copy of a reflected value, destroyed with its scope.
struct UnkReflValueCopy_l0958c8 {
    UnkReflValue value;

    UnkReflValueCopy_l0958c8(const UnkReflValue& src, u32 by_reference) {
        value.data = nullptr;
        value.type = nullptr;
        value.alloc_flags = src.alloc_flags;
        const CType* type = src.type;
        const void* object = nullptr;
        if (type)
            object = src.by_reference == 1 || type->m_size > 8 ? src.data : &src;
        fn_71000a18d4(&value, type, object, by_reference);
    }
    ~UnkReflValueCopy_l0958c8() { fn_71000a1c60(&value); }
};

// The slot at `index`, the array grown to hold it when it may grow.
static inline UnkReflValueElem_7100095acc& SlotAt(UnkReflValueList_l095774& list, u32 index) {
    if (list.grow_on_access && list.count <= index) {
        if (list.capacity <= index && list.step != 0)
            list.Reserve((index / list.step + 1) * list.step);
        fn_7100095ff4(reinterpret_cast<Unk1_7100095ff4*>(&list), index + 1);
    }
    return list.data[index];
}

UnkReflValueList_l095774 fn_71000958c8(UnkReflFunctionEx_l095774* self, const UnkReflArgs_l095774* args) {
    UnkReflValueList_l095774 result(static_cast<const UnkReflValueList_l095774&>(self->params));
    if (args->count == 0)
        return result;
    u64 given = 0;
    for (u32 slot = 0; slot < result.count; ++slot) {
        if (result.data[slot].value.type)
            continue;
        {
            const UnkReflValue& source = args->data[given].value;
            const UnkReflValueCopy_l0958c8 value(source, source.by_reference);
            fn_71000a1ba4(reinterpret_cast<UnkAssignedRecord_a1ba4*>(&SlotAt(result, slot).value),
                          reinterpret_cast<const UnkAssignedRecord_a1ba4*>(&value.value));
        }
        ++given;
        if (given >= args->count)
            break;
    }
    return result;
}
