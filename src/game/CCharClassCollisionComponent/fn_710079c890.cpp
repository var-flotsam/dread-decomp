#include "types.h"
#include "base/core/AssetName.h"
#include "base/global/CStrId.h"
#include "base/UnkPooledStrId.h"

namespace base {
struct UnkStrIdMember;
namespace global {
template <class K, class V>
struct CRntSmallDictionary;
}
}  // namespace base

// The allocator of the dictionary's arrays (only the two slots used here are known).
struct Unk0_710079c890 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void* vf_0x40(u64 size, u32 align, u32 flags);
    virtual void vf_0x48(void* p);
};

// The dictionary type the callers declare this function with.
using UnkColMatDict_ovb0046 = base::global::CRntSmallDictionary<base::UnkStrIdMember, u32>;

using UnkKey_710079c890 = base::UnkPooledStrId<g_string_pool>;

// The dictionary as this function reads it: two parallel arrays sharing a count and a capacity.
struct UnkColMatDict_710079c890 {
    u32* field_0x0;                     // 0x0
    UnkKey_710079c890* field_0x8;       // 0x8
    u32 field_0x10;                     // 0x10
    u32 field_0x14;                     // 0x14
    u32 field_0x18;                     // 0x18
    u32 field_0x1c;                     // 0x1c
    Unk0_710079c890* field_0x20;  // 0x20
};

// Grows both arrays to hold n entries: the values are copied, the keys moved.
void fn_710079c890(UnkColMatDict_ovb0046* self, u32 n) {
    UnkColMatDict_710079c890* dict = reinterpret_cast<UnkColMatDict_710079c890*>(self);
    if (dict->field_0x14 >= n)
        return;
    u32* values = static_cast<u32*>(dict->field_0x20->vf_0x40(sizeof(u32) * n, 8, dict->field_0x1c));
    UnkKey_710079c890* keys =
        static_cast<UnkKey_710079c890*>(dict->field_0x20->vf_0x40(sizeof(UnkKey_710079c890) * n, 8, dict->field_0x1c));
    if (dict->field_0x0) {
        __builtin_memcpy(values, dict->field_0x0, sizeof(u32) * dict->field_0x10);
        dict->field_0x20->vf_0x48(dict->field_0x0);
    }
    if (dict->field_0x8) {
        UnkKey_710079c890* old = dict->field_0x8;
        UnkKey_710079c890* dst = keys;
        for (u32 i = 0; i < dict->field_0x10; ++i, ++dst, ++old) {
            dst->data = old->data;
            old->data = &g_string_pool->empty;
            old->~UnkKey_710079c890();
        }
        dict->field_0x20->vf_0x48(dict->field_0x8);
    }
    dict->field_0x0 = values;
    dict->field_0x8 = keys;
    dict->field_0x14 = n;
}
