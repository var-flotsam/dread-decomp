// CCharClassEnemyLifeComponent's unit (tools/tu_map.py unit 1366): the constructor (fn_71008b4544; the
// base constructor fn_71008bca30, the vtable 0x7101a7de00, the member at +0xa8 (fn_71008c2da8), the flag
// at +0x118, 0.01 at +0x11c, the two empty string ids at +0x120 and +0x128, then cleared words) and the
// destructor (fn_71008b46cc; the string ids, the member at +0xa8 (fn_71008c2de0), then the base
// destructor fn_71008bcb3c), as CCharClassItemLifeComponent's and CCharClassEmmyAIComponent's.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CStrId.h"
#include "game/CCharClassLifeComponent.h"
#include "game/CDamageSourceFactor.h"
#include "types.h"

extern void* g_unk_7101a7de00[];

using base::global::StringPoolEntry;

struct UnkEnemyLifeComponent_ovb0090 {
    void** vtable;
    u8 pad_0x8[0xa0];
    u8 oDamageSourceFactor[0x70];
    bool bShouldDieWithPowerBomb;
    u8 pad_0x119[3];
    f32 fDamageFXTime;
    base::global::CStrId field_0x120;
    base::global::CStrId field_0x128;
    u64 field_0x130;
    u16 field_0x138;
    u8 pad_0x13a[2];
    u32 field_0x13c[3];
    bool bDashMeleeAppliesNonLethalDamage;
};

static inline void InitEmptyId(StringPoolEntry** id) {
    *id = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    *id = &g_string_pool->empty;
}

void fn_71008b4544(UnkEnemyLifeComponent_ovb0090* self) {
    fn_71008bca30(self);
    self->vtable = g_unk_7101a7de00 + 2;
    fn_71008c2da8(self->oDamageSourceFactor);
    self->bShouldDieWithPowerBomb = true;
    self->fDamageFXTime = 0.01f;
    InitEmptyId(&self->field_0x120.data);
    InitEmptyId(&self->field_0x128.data);
    self->field_0x13c[0] = 0;
    self->field_0x13c[1] = 0;
    self->field_0x13c[2] = 0;
    self->field_0x130 = 0;
    self->field_0x138 = 0;
    self->bDashMeleeAppliesNonLethalDamage = true;
}

using base::UnkStrIdMember;

void fn_71008b46cc(char* self) {
    auto* component = reinterpret_cast<UnkEnemyLifeComponent_ovb0090*>(self);
    *reinterpret_cast<char**>(self) = reinterpret_cast<char*>(g_unk_7101a7de00) + 0x10;
    reinterpret_cast<UnkStrIdMember*>(&component->field_0x128)->~UnkStrIdMember();
    reinterpret_cast<UnkStrIdMember*>(&component->field_0x120)->~UnkStrIdMember();
    fn_71008c2de0(component->oDamageSourceFactor);
    fn_71008bcb3c(self);
}
