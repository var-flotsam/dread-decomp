// CCharClassDemolitionBlockLifeComponent's unit (tools/tu_map.py unit 1362): the constructor (fn_71008af84c;
// the base constructor fn_71008bca30, the vtable, the member at +0xa8 (fn_71008c2da8), the tunable
// defaults, then three empty string ids at +0x138..+0x148) and the destructor (fn_71008afa5c; the string
// ids, the member at +0xa8 (fn_71008c2de0), then the base destructor fn_71008bcb3c), as
// CCharClassEnemyLifeComponent's.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CStrId.h"
#include "game/CCharClassLifeComponent.h"
#include "game/CDamageSourceFactor.h"
#include "types.h"

extern void* g_unk_7101a7dca0[];

using base::global::StringPoolEntry;

struct UnkDemolitionBlockLifeComponent_ovb0120 {
    void** vtable;
    u8 pad_0x8[0xa0];
    u8 oDamageSourceFactor[0x70];
    u32 iHitCount;
    f32 fTimeAfterHuskDestroyed;
    f32 fTimeAfterFirstHit;
    f32 fTimeMaterialExplosive;
    f32 fTimeAfterDiffuseHuskDestroyed;
    u32 eDemolitionPhase;
    bool bHuskInitiallyRemoved;
    u8 pad_0x131[7];
    base::global::CStrId field_0x138;
    base::global::CStrId field_0x140;
    base::global::CStrId field_0x148;
};

static inline void InitEmptyId(StringPoolEntry** id) {
    *id = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    *id = &g_string_pool->empty;
}

void fn_71008af84c(UnkDemolitionBlockLifeComponent_ovb0120* self) {
    fn_71008bca30(self);
    self->vtable = g_unk_7101a7dca0 + 2;
    fn_71008c2da8(self->oDamageSourceFactor);
    self->iHitCount = 3;
    self->fTimeAfterHuskDestroyed = 0.1f;
    self->fTimeAfterFirstHit = 0.35f;
    self->fTimeMaterialExplosive = 0.2f;
    self->fTimeAfterDiffuseHuskDestroyed = 0.5f;
    self->eDemolitionPhase = 0;
    self->bHuskInitiallyRemoved = false;
    InitEmptyId(&self->field_0x138.data);
    InitEmptyId(&self->field_0x140.data);
    InitEmptyId(&self->field_0x148.data);
}

using base::UnkStrIdMember;

void fn_71008afa5c(char* self) {
    auto* component = reinterpret_cast<UnkDemolitionBlockLifeComponent_ovb0120*>(self);
    *reinterpret_cast<char**>(self) = reinterpret_cast<char*>(g_unk_7101a7dca0) + 0x10;
    reinterpret_cast<UnkStrIdMember*>(&component->field_0x148)->~UnkStrIdMember();
    reinterpret_cast<UnkStrIdMember*>(&component->field_0x140)->~UnkStrIdMember();
    reinterpret_cast<UnkStrIdMember*>(&component->field_0x138)->~UnkStrIdMember();
    fn_71008c2de0(component->oDamageSourceFactor);
    fn_71008bcb3c(self);
}
