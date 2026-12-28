// CCharClassHydrogigaAIComponent unit (tools/tu_map.py unit 880): the constructor (fn_71005b981c). The
// boss AI component's base, the vtable, an array of owned objects at +0x528 (allocator flags 4), four
// tuning floats, the members from +0x578 (each by its own constructor), and the flags at +0x409,
// +0x40b, +0x4dc and +0x4fc.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CCharClassHydrogigaAIComponent.h"
#include "game/CDamageSourceFactor.h"
#include "game/UnkBossAIComponent.h"
#include "reflected/CCharClassAIComponent.h"
#include "types.h"

struct UnkOwned_hg {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Delete();  // 0x10
};

// An owning pointer: destroying it deletes the object through its vtable.
struct UnkOwnedPtr_hg {
    UnkOwned_hg* ptr;
    ~UnkOwnedPtr_hg() {
        UnkOwned_hg* p = ptr;
        ptr = nullptr;
        if (p)
            p->Delete();
    }
};

void fn_71005ad514(void* member);
void fn_71005ad8fc(void* member);
void CCharClassHydrogigaPolypsAttack_Construct(void* member);
void fn_71005b23bc(void* member);
void fn_71005b279c(void* member);

struct UnkCharClassHydrogigaAIComponent : UnkBossAIComponent {
    base::global::CRntVector<UnkOwnedPtr_hg> field_0x528;
    f32 field_0x550[3];
    u8 pad_0x55c[4];
    f32 fTurbineRestoreTime;
    u8 pad_0x564[0x14];
    u8 oDamageSourceFactorClose[0x70];
    u8 oDamageSourceFactorOpen[0x70];
    u8 oDamageSourceFactorDry[0x70];
    u8 oDamageSourceFactorPolyps[0x70];
    u8 oHydrogigaBraidAttackDef[0xf8];
    u8 oHydrogigaMaelstormAttackDef[0xf0];
    u8 oHydrogigaPolypsAttackDef[0x178];
    u8 oHydrogigaTentacleBashAttackDef[0xf0];
    u8 field_0xb88[0x8];
};

void fn_71005b981c(UnkCharClassHydrogigaAIComponent* self) {
    fn_710041a198(self);
    self->vtable = g_unk_7101a50aa0 + 2;
    new (&self->field_0x528) base::global::CRntVector<UnkOwnedPtr_hg>(4);
    self->field_0x550[0] = 5.0f;
    self->field_0x550[1] = 5.0f;
    self->field_0x550[2] = 5.0f;
    self->fTurbineRestoreTime = 10.0f;
    fn_71008c2da8(self->oDamageSourceFactorClose);
    fn_71008c2da8(self->oDamageSourceFactorOpen);
    fn_71008c2da8(self->oDamageSourceFactorDry);
    fn_71008c2da8(self->oDamageSourceFactorPolyps);
    fn_71005ad514(self->oHydrogigaBraidAttackDef);
    fn_71005ad8fc(self->oHydrogigaMaelstormAttackDef);
    CCharClassHydrogigaPolypsAttack_Construct(self->oHydrogigaPolypsAttackDef);
    fn_71005b23bc(self->oHydrogigaTentacleBashAttackDef);
    fn_71005b279c(self->field_0xb88);
    self->field_0x409 = 0;
    self->field_0x40b = 1;
    self->field_0x4fc = 0x101;
    reinterpret_cast<CCharClassAIComponent*>(self)->debug_label_fixed_on_screen = true;
}
