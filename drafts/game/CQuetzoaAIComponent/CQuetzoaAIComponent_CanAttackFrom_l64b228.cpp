// CQuetzoaAIComponent: whether the charge or the energy wave attack can hit the owner's target from a
// given position. Names and layouts are placeholders.
#include "game/CQuetzoaEnergyWaveAttack.h"
#include "game/UnkActor.h"
#include "game/UnkEnergyWaveAttack_ovb0102.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU315.h"
#include "game/UnkVec3.h"
#include "types.h"

struct UnkChargeAttack_l644084;
struct UnkQuetzoaChargeAttack_l644148;
struct UnkChargeVec_l644148;
struct UnkEnergyWaveAttack;
struct UnkAttack_A2_b68;

void fn_7100644080(UnkChargeAttack_l644084* self, f32* from, const f32* side);
bool fn_7100644084(UnkChargeAttack_l644084* self, const f32* from, const f32* side, f32* out);
bool fn_71006444ac(UnkQuetzoaChargeAttack_l644148* self, const UnkChargeVec_l644148* from,
                   const UnkChargeVec_l644148* dir, UnkChargeVec_l644148* out);
void* CAttack_GetPreset(UnkAttack_A2_b68* self, u32 value);
void fn_7100645568(UnkEnergyWaveAttack* self, UnkVec3* pos, const f32* facing);
bool CQuetzoaEnergyWaveAttack_ComputeAimDirection(UnkEnergyWaveAttack_ovb0102* self, const UnkVec3_ovb0102* pos,
                                                  const f32* facing, UnkVec3_ovb0102* dir);

struct UnkAttackPreset_l64b228 {
    u8 pad_0x0[0x10];
    u8 field_0x10;
};

struct UnkQuetzoaAI_l64b228 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x1108];
    u32 mode;  // 0x1140
    u8 pad_0x1144[0x1385c];
    u8 charge[0x40];  // 0x149a0
    u8 wave[0x40];    // 0x149e0
};
static_assert(__builtin_offsetof(UnkQuetzoaAI_l64b228, mode) == 0x1140, "layout");
static_assert(__builtin_offsetof(UnkQuetzoaAI_l64b228, charge) == 0x149a0, "layout");

bool fn_710064b228(UnkQuetzoaAI_l64b228* self, const UnkVec3_ovb0102* pos) {
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!target)
        return false;

    const f32 target_x = target->field_0x44;
    UnkVec3_ovb0102 out = {0.0f, 0.0f, 0.0f};
    UnkVec3_ovb0102 side = {pos->x < target_x ? 1.0f : -1.0f, 0.0f, 0.0f};
    UnkVec3_ovb0102 from;
    from.x = pos->x;
    from.y = pos->y;
    from.z = pos->z;

    UnkChargeAttack_l644084* charge = reinterpret_cast<UnkChargeAttack_l644084*>(self->charge);
    fn_7100644080(charge, &from.x, &side.x);
    if (IsPositionOnScreen(g_unk_7101d47300, &from, 0, 0) && fn_7100644084(charge, &from.x, &side.x, &out.x)) {
        UnkVec3_ovb0102 hit = {0.0f, 0.0f, 0.0f};
        if (fn_71006444ac(reinterpret_cast<UnkQuetzoaChargeAttack_l644148*>(charge),
                          reinterpret_cast<const UnkChargeVec_l644148*>(&from),
                          reinterpret_cast<const UnkChargeVec_l644148*>(&out),
                          reinterpret_cast<UnkChargeVec_l644148*>(&hit)))
            return true;
    }

    UnkAttackPreset_l64b228* preset = static_cast<UnkAttackPreset_l64b228*>(
        CAttack_GetPreset(reinterpret_cast<UnkAttack_A2_b68*>(self->wave), self->mode));
    if (preset->field_0x10) {
        from.x = pos->x;
        from.y = pos->y;
        from.z = pos->z;
        UnkEnergyWaveAttack_ovb0102* wave = reinterpret_cast<UnkEnergyWaveAttack_ovb0102*>(self->wave);
        fn_7100645568(reinterpret_cast<UnkEnergyWaveAttack*>(wave), reinterpret_cast<UnkVec3*>(&from), &side.x);
        if (!IsPositionOnScreen(g_unk_7101d47300, &from, 0, 0))
            return false;
        if (CQuetzoaEnergyWaveAttack_ComputeAimDirection(wave, &from, &side.x, &out))
            return fn_71006457c4(wave, &from, &out);
    }
    return false;
}
