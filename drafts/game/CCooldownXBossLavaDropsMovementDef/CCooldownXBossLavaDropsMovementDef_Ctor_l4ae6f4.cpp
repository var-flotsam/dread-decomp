// CCooldownXBossLavaDropsMovementDef: constructor. Runs the attack-def base constructor, sets the
// vtable, the float tuning values and two empty arrays. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "game/CCharClassCooldownXBossAttack.h"
#include "game/CCooldownXBossLavaDropsMovementDef.h"
#include "types.h"

extern void* g_unk_7101a3e0b8[];

struct UnkLavaDropsList {
    void** vtable;
    u8 pad_0x8[0x18];
    void* field_0x20;
    void* field_0x28;
    u32 field_0x30;
    bool field_0x34;
    u32 field_0x38;
};

struct UnkCooldownXBossLavaDropsMovementDef {
    void** vtable;
    u8 pad_0x8[0xf8];
    f32 field_0x100;
    f32 field_0x104;
    f32 field_0x108;
    f32 field_0x10c;
    f32 field_0x110;
    f32 field_0x114;
    f32 field_0x118;
    f32 field_0x11c;
    f32 field_0x120;
    f32 field_0x124;
    UnkLavaDropsList list;
    base::IAllocator* field_0x160;
    void* field_0x168;
    void* field_0x170;
    u32 field_0x178;
    bool field_0x17c;
    u32 field_0x180;
    base::IAllocator* field_0x188;
};

void fn_71004ae6f4(UnkCooldownXBossLavaDropsMovementDef* self) {
    fn_71004a09b4(reinterpret_cast<UnkCooldownXBossAttackDef*>(self));
    self->field_0x100 = 0.3f;
    self->field_0x104 = 0.3f;
    self->field_0x108 = 0.1f;
    self->field_0x10c = 1.5f;
    self->field_0x110 = 0.2f;
    self->field_0x114 = 100.0f;
    self->field_0x118 = 5.0f;
    self->field_0x11c = 200.0f;
    self->vtable = g_unk_7101a3e0b8 + 2;
    self->field_0x120 = 500.0f;
    self->field_0x124 = 700.0f;
    UnkLavaDropsList* list = &self->list;
    list->vtable = g_unk_7101a3e090 + 2;
    list->field_0x20 = nullptr;
    list->field_0x28 = nullptr;
    list->field_0x30 = 10;
    list->field_0x34 = true;
    list->field_0x38 = 0xf;
    self->field_0x160 = GetDefaultAllocator();
    self->field_0x168 = nullptr;
    self->field_0x170 = nullptr;
    self->field_0x178 = 10;
    self->field_0x17c = true;
    self->field_0x180 = 0xf;
    self->field_0x188 = GetDefaultAllocator();
}
