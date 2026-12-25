// CQuetzoaAIComponent's unit: the component's constructor. Runs the base constructor and two member
// constructors, builds two callback sets and clears its fields, then calls its own vtable slot 3.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/CAbilityGhostAura.h"
#include "game/CBossAIComponent.h"
#include "base/global/CRntVector.h"
#include "game/CQuetzoaAIComponent.h"
#include "game/CQuetzoaChargeAttack.h"
#include "game/CQuetzoaEnergyWaveAttack.h"
#include "game/UnkTU341.h"
#include "types.h"

struct UnkQuetzoaAI_l64bd30 {
    void** vtable;
    u8 pad_0x8[0x14998];
    char field_0x149a0[0x40];
    char field_0x149e0[0x40];
    u64 field_0x14a20;
    u64 field_0x14a28;
    void** field_0x14a30;
    u64 field_0x14a38;
    u64 field_0x14a40;
    u32 field_0x14a48;
    bool field_0x14a4c;
    u32 field_0x14a50;
    base::IAllocator* field_0x14a58;
    u32 field_0x14a60;
    u64 field_0x14a68;
    u32 field_0x14a70;
    u8 pad_0x14a74[4];
    void** field_0x14a78;
    u64 field_0x14a80;
    u64 field_0x14a88;
    u32 field_0x14a90;
    bool field_0x14a94;
    u32 field_0x14a98;
    base::IAllocator* field_0x14aa0;
    u32 field_0x14aa8;
    u64 field_0x14ab0;
    u32 field_0x14ab8;
    u8 pad_0x14abc[4];
    u64 field_0x14ac0[4];
    u64 field_0x14ae0;
    u8 field_0x14ae8;
    u8 pad_0x14ae9[0xb];
    u32 field_0x14af4;
    u32 field_0x14af8;
    u32 field_0x14afc;
    void** field_0x14b00;
    u64 field_0x14b08;
    u64 field_0x14b10;
    u64 field_0x14b18;
};

void fn_710064bd30(UnkQuetzoaAI_l64bd30* self) {
    fn_71003ac064(reinterpret_cast<UnkBossAI_l3ac064*>(self));
    self->vtable = g_unk_7101a5a240 + 2;
    fn_7100643e98(self->field_0x149a0);
    fn_7100645370(self->field_0x149e0);
    self->field_0x14a20 = 0;
    self->field_0x14a28 = 0;
    self->field_0x14a30 = g_unk_7101a20998 + 2;
    self->field_0x14a38 = 0;
    self->field_0x14a40 = 0;
    self->field_0x14a48 = 10;
    self->field_0x14a4c = true;
    self->field_0x14a50 = 0xf;
    self->field_0x14a58 = GetDefaultAllocator();
    self->field_0x14a60 = 0;
    self->field_0x14a68 = 0;
    self->field_0x14a70 = 0;
    self->field_0x14a78 = g_unk_7101a20998 + 2;
    self->field_0x14a30 = g_unk_7101a20950 + 2;
    self->field_0x14a80 = 0;
    self->field_0x14a88 = 0;
    self->field_0x14a90 = 10;
    self->field_0x14a94 = true;
    self->field_0x14a98 = 0xf;
    self->field_0x14aa0 = GetDefaultAllocator();
    self->field_0x14aa8 = 0;
    self->field_0x14a78 = g_unk_7101a20950 + 2;
    self->field_0x14ab0 = 0;
    self->field_0x14ab8 = 0;
    self->field_0x14af4 = 0;
    self->field_0x14af8 = 0;
    self->field_0x14afc = 0;
    self->field_0x14ac0[0] = 0;
    self->field_0x14ac0[1] = 0;
    self->field_0x14ac0[2] = 0;
    self->field_0x14ac0[3] = 0;
    self->field_0x14ae0 = 0;
    self->field_0x14ae8 = 0;
    self->field_0x14b00 = g_unk_7101a22d48 + 2;
    self->field_0x14b08 = 0;
    self->field_0x14b10 = 0;
    self->field_0x14b18 = 0;
    reinterpret_cast<void (*)(UnkQuetzoaAI_l64bd30*)>(self->vtable[3])(self);
}
