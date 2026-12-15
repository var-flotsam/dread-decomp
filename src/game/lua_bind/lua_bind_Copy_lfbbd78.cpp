// lua_bind unit: copy-constructs a registry object (unit 1115's vtable): a name, a small dictionary of
// arrays of arrays keyed by words, a block copied out of line and two plain arrays. Names and layouts
// are placeholders.
#include <new>

#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkInnerVec.h"
#include "game/UnkTU1115.h"
#include "types.h"

using base::global::CRntSmallDictionary;
using base::global::CRntVector;
using base::global::CStrId;

typedef CRntVector<UnkInnerVec> UnkOuterVec;
void CopyConstructNestedRntVector(UnkOuterVec* self, const UnkOuterVec* other);

struct UnkEntry_l6fb648;
using UnkEntryPairArray_l6fb648 = CRntSmallDictionary<u32, UnkEntry_l6fb648>;
void fn_71006fb648(UnkEntryPairArray_l6fb648* self, u32 capacity);

char* fn_7100fbbfe8(char* p0, char* p1);

struct UnkEntry_lfbbd78 {
    UnkOuterVec lists;
    u32 field_0x28;
};
static_assert(sizeof(UnkEntry_lfbbd78) == 0x30, "layout");

struct UnkBlock_lfbbd78 {
    u8 pad_0x0[0x28];
};

struct UnkPair_lfbbd78 {
    u64 field_0x0;
    u64 field_0x8;
};

struct UnkRegObj_lfbbd78 {
    char* vtable;
    CStrId name;                                       // 0x8
    u8 field_0x10;
    CRntSmallDictionary<u32, UnkEntry_lfbbd78> entries;  // 0x18
    UnkBlock_lfbbd78 field_0x40;
    CRntVector<u64> field_0x68;
    u64 field_0x90;
    CRntVector<u32> field_0x98;
    UnkPair_lfbbd78 field_0xc0;
};
static_assert(__builtin_offsetof(UnkRegObj_lfbbd78, field_0x40) == 0x40, "layout");
static_assert(__builtin_offsetof(UnkRegObj_lfbbd78, field_0x98) == 0x98, "layout");
static_assert(sizeof(UnkRegObj_lfbbd78) == 0xd0, "layout");

void fn_7100fbbd78(UnkRegObj_lfbbd78* self, const UnkRegObj_lfbbd78* other) {
    self->vtable = reinterpret_cast<char*>(g_unk_7101a6b820) + 0x10;
    new (&self->name) CStrId(other->name);
    self->field_0x10 = other->field_0x10;

    auto& entries = self->entries;
    const auto& source = other->entries;
    entries.values = nullptr;
    entries.keys = nullptr;
    entries.count = 0;
    entries.capacity = 0;
    entries.step = source.step;
    entries.flags = source.flags;
    entries.allocator = source.allocator;
    fn_71006fb648(reinterpret_cast<UnkEntryPairArray_l6fb648*>(&entries), source.count);
    entries.count = source.count;
    for (u64 i = 0; i < entries.count; ++i) {
        UnkEntry_lfbbd78* dst = &entries.values[i];
        const UnkEntry_lfbbd78* src = &source.values[i];
        CopyConstructNestedRntVector(&dst->lists, &src->lists);
        dst->field_0x28 = src->field_0x28;
    }
    __builtin_memcpy(entries.keys, source.keys, (u64)source.count * 4);
    entries.count = source.count;

    fn_7100fbbfe8(reinterpret_cast<char*>(&self->field_0x40),
                  reinterpret_cast<char*>(const_cast<UnkBlock_lfbbd78*>(&other->field_0x40)));
    new (&self->field_0x68) CRntVector<u64>(other->field_0x68);
    self->field_0x90 = other->field_0x90;
    new (&self->field_0x98) CRntVector<u32>(other->field_0x98);
    self->field_0xc0 = other->field_0xc0;
}
