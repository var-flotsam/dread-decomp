// CPowerBombMovement's unit: a constructor on the bomb movement base: vtable, an allocator-backed
// array, a few small members and a cleared block, then its own vf_0x18. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkBombMovement;
void CBombMovement_Construct(UnkBombMovement* self);

extern void* g_unk_7101a95000[];

struct UnkPowerBombCtor {
    void** vtable;
    u8 pad_0x8[0x4b0];
    u64 field_0x4b8;
    u64 field_0x4c0;
    u32 field_0x4c8;
    bool field_0x4cc;
    u32 field_0x4d0;
    u8 pad_0x4d4[4];
    base::IAllocator* field_0x4d8;
    u8 field_0x4e0;
    u8 pad_0x4e1[3];
    u8 field_0x4e4[8];
    u8 field_0x4ec;
    u8 pad_0x4ed;
    u8 field_0x4ee[4];
    u8 pad_0x4f2[2];
    u8 field_0x4f4[0x38];
    u8 field_0x52c[4];
};

void fn_7100aaf8c4(UnkPowerBombCtor* self) {
    CBombMovement_Construct(reinterpret_cast<UnkBombMovement*>(self));
    self->field_0x4b8 = 0;
    self->vtable = g_unk_7101a95000 + 2;
    self->field_0x4c0 = 0;
    self->field_0x4c8 = 10;
    self->field_0x4cc = true;
    self->field_0x4d0 = 15;
    self->field_0x4d8 = GetDefaultAllocator();
    self->field_0x4e0 = 0;
    __builtin_memset(self->field_0x4ee, 0, 4);
    __builtin_memset(self->field_0x4e4, 0, 8);
    self->field_0x4ec = 0;
    __builtin_memset(self->field_0x4f4, 0, 0x38);
    __builtin_memset(self->field_0x52c, 0, 4);
    reinterpret_cast<void (*)(UnkPowerBombCtor*)>(self->vtable[3])(self);
}
