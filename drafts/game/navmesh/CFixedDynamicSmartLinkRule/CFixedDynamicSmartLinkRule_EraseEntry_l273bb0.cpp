// CFixedDynamicSmartLinkRule's unit: erase the 0x50-byte entry an iterator points at from an engine array, moving
// each later entry down one and destroying the moved-from one. Returns the iterator at the same index.
// Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "game/navmesh/CFixedDynamicSmartLinkRule.h"
#include "types.h"

struct __attribute__((packed)) UnkUnaligned64 {
    u64 value;
};

struct UnkTail13 {
    u8 bytes[13];
};

struct UnkSmartLinkEntry {
    u32 field_0x0;
    UnkUnaligned64 field_0x4;
    u32 field_0xc;
    u64 field_0x10;
    u64 field_0x18;
    u32 field_0x20;
    u8 field_0x24;
    u8 pad_0x25[3];
    u32 field_0x28;
    u8 pad_0x2c[4];
    u64 field_0x30;
    u64 field_0x38;
    UnkTail13 field_0x40;
    u8 pad_0x4d[3];

    UnkSmartLinkEntry(UnkSmartLinkEntry&& o) {
        field_0x0 = o.field_0x0;
        field_0x4 = o.field_0x4;
        field_0xc = o.field_0xc;
        field_0x10 = o.field_0x10;
        field_0x18 = o.field_0x18;
        o.field_0x10 = 0;
        o.field_0x18 = 0;
        field_0x20 = o.field_0x20;
        field_0x24 = o.field_0x24;
        field_0x28 = o.field_0x28;
        field_0x30 = o.field_0x30;
        field_0x38 = o.field_0x38;
        field_0x40 = o.field_0x40;
    }
    ~UnkSmartLinkEntry() { fn_710026ead0(this); }
};

static inline void EraseAt(base::global::CRntVector<UnkSmartLinkEntry>* self, u32 index) {
    if (index >= self->count)
        return;
    self->data[index].~UnkSmartLinkEntry();
    for (u32 i = index; i < self->count - 1; ++i) {
        UnkSmartLinkEntry* src = &self->data[i] + 1;
        new (src - 1) UnkSmartLinkEntry(static_cast<UnkSmartLinkEntry&&>(*src));
        (&self->data[i] + 1)->~UnkSmartLinkEntry();
    }
    self->count = self->count - 1;
}

UnkSmartLinkEntry* fn_7100273bb0(base::global::CRntVector<UnkSmartLinkEntry>* self, UnkSmartLinkEntry* it) {
    u32 index = (u32)(it - self->data);
    EraseAt(self, index);
    return &self->data[index];
}
