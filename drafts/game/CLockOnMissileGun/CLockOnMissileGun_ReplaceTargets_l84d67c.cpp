// CLockOnMissileGun unit: replaces the gun's list of up to five target records with the
// accepted records of an incoming list. Names and layouts are placeholders.
#include "types.h"

struct UnkRefObj_84d67c {
    void** vtable;
    s32 ref_count;
};

#pragma pack(push, 4)
struct UnkTargetRec_84d67c {
    UnkRefObj_84d67c* ref;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u16 field_0x14;
};

struct UnkTargetList_84d67c {
    u32 count;
    UnkTargetRec_84d67c items[1];
};

struct UnkGun_84d67c {
    u8 pad_0x0[0x1920];
    u32 count;
    UnkTargetRec_84d67c items[5];
    u8 locked;
};
#pragma pack(pop)

bool fn_7100ab9a1c(UnkTargetRec_84d67c* rec);

static inline void Release(UnkRefObj_84d67c* p) {
    if (p && --p->ref_count == 0)
        reinterpret_cast<void (*)(UnkRefObj_84d67c*)>(p->vtable[2])(p);
}

void fn_710084d67c(UnkGun_84d67c* self, UnkTargetList_84d67c* in) {
    if (self->locked)
        return;
    for (u64 i = 0; i < self->count; i++)
        Release(self->items[i].ref);
    self->count = 0;
    for (UnkTargetRec_84d67c* src = in->items; src != in->items + in->count; src++) {
        if (!fn_7100ab9a1c(src))
            continue;
        u32 n = self->count;
        if (n > 4)
            continue;
        UnkTargetRec_84d67c* dst = &self->items[n];
        dst->ref = nullptr;
        UnkRefObj_84d67c* r = src->ref;
        if (r) {
            r->ref_count++;
            Release(dst->ref);
            dst->ref = r;
            n = self->count;
        }
        dst->field_0x8 = src->field_0x8;
        dst->field_0xc = src->field_0xc;
        dst->field_0x10 = src->field_0x10;
        dst->field_0x14 = src->field_0x14;
        self->count = n + 1;
    }
}
