// CPowerBombMovement's unit: the constructor over the bomb movement base: vtable, an empty
// allocator-backed array, a few flags and a cleared block, then its own vf_0x18. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkBombMovement;
void CBombMovement_Construct(UnkBombMovement* self);  // the base constructor

extern void* g_unk_7101a95000[];

struct UnkPowerBombCtor {
    void** vtable;
    u8 pad_0x8[0x4b0];
    u64 field_0x4b8;
    u64 field_0x4c0;
    u32 field_0x4c8;
    bool field_0x4cc;
    u32 field_0x4d0;
    base::IAllocator* field_0x4d8;
    bool field_0x4e0;
    u8 pad_0x4e1[3];
    bool field_0x4e4[9];
    u8 pad_0x4ed;
    bool field_0x4ee[4];
    u32 field_0x4f4[15];
};
static_assert(__builtin_offsetof(UnkPowerBombCtor, field_0x4ee) == 0x4ee);
static_assert(__builtin_offsetof(UnkPowerBombCtor, field_0x4f4) == 0x4f4);

void fn_7100aaf8c4(UnkPowerBombCtor* self) {
    CBombMovement_Construct(reinterpret_cast<UnkBombMovement*>(self));
    self->field_0x4b8 = 0;
    self->vtable = g_unk_7101a95000 + 2;
    self->field_0x4c0 = 0;
    self->field_0x4c8 = 10;
    self->field_0x4cc = true;
    self->field_0x4d0 = 15;
    self->field_0x4d8 = GetDefaultAllocator();
    self->field_0x4e0 = false;
    for (bool& flag : self->field_0x4ee) {
        flag = false;
    }
    for (bool& flag : self->field_0x4e4) {
        flag = false;
    }
    for (u32& value : self->field_0x4f4) {
        value = 0;
    }
    reinterpret_cast<void (*)(UnkPowerBombCtor*)>(self->vtable[3])(self);
}
