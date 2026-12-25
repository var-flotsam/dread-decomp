// Constructor (copy of fn_710077e428 in CProtoCentralUnitComponent.cpp): base constructor, vtable, the
// container at +0xa00 (base vtable, empty array with step 10 and flags 0xf, final vtable, allocator),
// then the post-construction virtual call (slot 3).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU341.h"
#include "types.h"

struct UnkProtoCentralUnitBase;
extern void* g_unk_7101a6ef68[];

struct UnkMagmaCentralUnitComponent_d488 {
    void** vtable;
    u8 pad_0x8[0x9f8];
    void** field_0xa00;
    u64 field_0xa08;
    u64 field_0xa10;
    u32 field_0xa18;
    bool field_0xa1c;
    u32 field_0xa20;
    base::IAllocator* field_0xa28;
    u32 field_0xa30;
    u64 field_0xa38;
};

void fn_710077d488(UnkMagmaCentralUnitComponent_d488* self) {
    fn_710076e964(reinterpret_cast<UnkProtoCentralUnitBase*>(self));
    self->vtable = g_unk_7101a6ef68 + 2;
    self->field_0xa00 = g_unk_7101a20998 + 2;
    self->field_0xa08 = 0;
    self->field_0xa10 = 0;
    self->field_0xa18 = 10;
    self->field_0xa1c = true;
    self->field_0xa20 = 0xf;
    self->field_0xa28 = GetDefaultAllocator();
    self->field_0xa30 = 0;
    self->field_0xa00 = g_unk_7101a33fa0 + 2;
    self->field_0xa38 = 0;
    reinterpret_cast<void (*)(UnkMagmaCentralUnitComponent_d488*)>(self->vtable[3])(self);
}
