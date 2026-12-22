// CCooldownXBossLavaDropsMovementDef's unit (741): the constructor. The attack-def base, the vtable, ten float
// tuning values, a polymorphic list at +0x128 and an array at +0x168. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "game/CCharClassCooldownXBossAttack.h"
#include "game/CCooldownXBossLavaDropsMovementDef.h"
#include "types.h"

#include <new>

extern char g_unk_7101a3e0b8[];

struct UnkLavaDropsList {
    void** vtable = g_unk_7101a3e090 + 2;
    u8 pad_0x8[0x10];
    base::global::CRntVector<void*> field_0x18{15};
};

struct UnkLavaDropsBase_l4ae6f4 {
    void** vtable;
    u8 pad_0x8[0xf8];

    UnkLavaDropsBase_l4ae6f4() { fn_71004a09b4(reinterpret_cast<UnkCooldownXBossAttackDef*>(this)); }
};

namespace {

struct UnkLavaDrops_l4ae6f4 : UnkLavaDropsBase_l4ae6f4 {
    f32 field_0x100 = 0.3f;
    f32 field_0x104 = 0.3f;
    f32 field_0x108 = 0.1f;
    f32 field_0x10c = 1.5f;
    f32 field_0x110 = 0.2f;
    f32 field_0x114 = 100.0f;
    f32 field_0x118 = 5.0f;
    f32 field_0x11c = 200.0f;
    f32 field_0x120 = 500.0f;
    f32 field_0x124 = 700.0f;
    UnkLavaDropsList field_0x128;
    base::global::CRntVector<void*> field_0x168{15};

    UnkLavaDrops_l4ae6f4() {
        vtable = reinterpret_cast<void**>(g_unk_7101a3e0b8 + 0x10);
    }
};

}  // namespace

void fn_71004ae6f4(void* object) { new (object) UnkLavaDrops_l4ae6f4; }
