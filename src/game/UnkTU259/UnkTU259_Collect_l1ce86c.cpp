// Unit 259: collects the entries whose mask bits overlap the current mask into the active list,
// optionally repacking each entry's code first, then hands the active range on.
// Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "types.h"

using base::math::CVector3D;

struct UnkPackKind_ovb0262k {
    u8 pad_0x0[8];
    u32 kind;  // 0x8
};

struct UnkPackSource_ovb0262k {
    u8 pad_0x0[0x40];
    u32 bits;  // 0x40
};

struct UnkPackContext_ovb0262k {
    u8 pad_0x0[0x1c];
    u32 count;  // 0x1c
    u8 pad_0x20[0x370];
    UnkPackSource_ovb0262k* source;  // 0x390
    u8 pad_0x398[0xc];
    u16 field_0x3a4;
};

u32 fn_7100168f30(UnkPackKind_ovb0262k* self, u32 argument, u32 value, UnkPackContext_ovb0262k* context,
                  void* unused, const CVector3D* a, const CVector3D* b, f32 bias);
char* fn_710016998c(char* p0);

struct UnkCollectOwner_l1ce86c {
    u8 pad_0x0[0x18];
    u32 value;  // 0x18
};

struct UnkCollectEntry_l1ce86c {
    u8 pad_0x0[0x10];
    u32 mask;  // 0x10
    u8 pad_0x14[4];
    UnkCollectOwner_l1ce86c* owner;     // 0x18
    UnkPackContext_ovb0262k* context;  // 0x20
    u32 code;                          // 0x28
};

struct UnkCollectArgs_l1ce86c {
    char data[0x28];
};

struct UnkCollector_l1ce86c {
    u8 pad_0x0[0xa0130];
    UnkCollectEntry_l1ce86c* entries[0x2000];  // 0xa0130
    u32 entryCount;                            // 0xb0130
    u8 pad_0xb0134[0x1000c];
    UnkCollectEntry_l1ce86c* active[0x2000];  // 0xc0140
    u32 activeCount;                           // 0xd0140
    u8 pad_0xd0144[0x30aa83c];
    u32 field_0x317a980;
    u8 pad_0x317a984[4];
    UnkPackKind_ovb0262k packer;  // 0x317a988
    u8 pad_0x317a994[4];
    u32 mask;  // 0x317a998
};
static_assert(__builtin_offsetof(UnkCollector_l1ce86c, activeCount) == 0xd0140, "layout");
static_assert(__builtin_offsetof(UnkCollector_l1ce86c, mask) == 0x317a998, "layout");

struct UnkSortOwner_l1d2984;
void fn_71001d2984(UnkSortOwner_l1d2984* self, s32 lo, s32 hi);

void fn_71001ce86c(UnkCollector_l1ce86c* self, bool repack) {
    self->activeCount = 0;
    if (!repack) {
        for (u32 i = 0; i < self->entryCount; ++i) {
            UnkCollectEntry_l1ce86c* entry = self->entries[i];
            if (entry->mask & self->mask)
                self->active[self->activeCount++] = entry;
        }
        return;
    }

    self->field_0x317a980 = 3;
    self->packer.kind = 3;
    CVector3D origin;
    origin.x = 0.0f;
    origin.y = 0.0f;
    origin.z = 0.0f;
    for (u32 i = 0; i < self->entryCount; ++i) {
        UnkCollectEntry_l1ce86c* entry = self->entries[i];
        if (!(entry->mask & self->mask))
            continue;
        if (entry->owner != nullptr && entry->code != 0) {
            UnkCollectArgs_l1ce86c args;
            fn_710016998c(args.data);
            entry->code = fn_7100168f30(&self->packer, self->mask, entry->owner->value, entry->context,
                                        &args, &origin, &origin, 0.0f);
        }
        self->active[self->activeCount++] = entry;
    }
    fn_71001d2984(reinterpret_cast<UnkSortOwner_l1d2984*>(self), 0, self->activeCount - 1);
}
