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
    u8 charge[0x40];                    // 0x149a0
    UnkEnergyWaveAttack_ovb0102 wave;  // 0x149e0

    // The energy wave's preset for the current mode.
    UnkAttackPreset_l64b228* WavePreset() {
        return static_cast<UnkAttackPreset_l64b228*>(
            CAttack_GetPreset(reinterpret_cast<UnkAttack_A2_b68*>(&wave), mode));
    }
};
static_assert(__builtin_offsetof(UnkQuetzoaAI_l64b228, mode) == 0x1140, "layout");
static_assert(__builtin_offsetof(UnkQuetzoaAI_l64b228, charge) == 0x149a0, "layout");

static inline void Clear(UnkVec3_ovb0102& v) {
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
}

// Whether the energy wave can hit from a position: its muzzle is on screen and the way to the target is clear.
static inline bool WaveHits(UnkEnergyWaveAttack_ovb0102& wave, UnkVec3_ovb0102& from, const UnkVec3_ovb0102& side,
                            UnkVec3_ovb0102& dir) {
    fn_7100645568(reinterpret_cast<UnkEnergyWaveAttack*>(&wave), reinterpret_cast<UnkVec3*>(&from), &side.x);
    return IsPositionOnScreen(g_unk_7101d47300, &from, 0, 0) &&
           CQuetzoaEnergyWaveAttack_ComputeAimDirection(&wave, &from, &side.x, &dir) &&
           fn_71006457c4(&wave, &from, &dir);
}

bool fn_710064b228(UnkQuetzoaAI_l64b228* self, const UnkVec3_ovb0102* pos) {
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!target)
        return false;

    const f32 target_x = target->field_0x44;
    UnkVec3_ovb0102 dir;
    Clear(dir);
    UnkVec3_ovb0102 side = {pos->x < target_x ? 1.0f : -1.0f, 0.0f, 0.0f};
    UnkVec3_ovb0102 from;
    from.x = pos->x;
    from.y = pos->y;
    from.z = pos->z;

    UnkChargeAttack_l644084* charge = reinterpret_cast<UnkChargeAttack_l644084*>(self->charge);
    fn_7100644080(charge, &from.x, &side.x);
    if (IsPositionOnScreen(g_unk_7101d47300, &from, 0, 0) && fn_7100644084(charge, &from.x, &side.x, &dir.x)) {
        UnkVec3_ovb0102 hit;
        Clear(hit);
        if (fn_71006444ac(reinterpret_cast<UnkQuetzoaChargeAttack_l644148*>(charge),
                          reinterpret_cast<const UnkChargeVec_l644148*>(&from),
                          reinterpret_cast<const UnkChargeVec_l644148*>(&dir),
                          reinterpret_cast<UnkChargeVec_l644148*>(&hit)))
            return true;
    }

    if (!self->WavePreset()->field_0x10)
        return false;
    from.x = pos->x;
    from.y = pos->y;
    from.z = pos->z;
    return WaveHits(self->wave, from, side, dir);
}
