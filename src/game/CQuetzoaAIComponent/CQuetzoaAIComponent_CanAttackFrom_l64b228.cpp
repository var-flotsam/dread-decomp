// CQuetzoaAIComponent: whether the charge or the energy wave attack can hit the owner's target from a
// given position.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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
struct UnkCancelAttack_ovb0128;
struct UnkQuetzoaAIComponent;

void fn_7100644080(UnkChargeAttack_l644084* self, f32* from, const f32* side);
bool fn_7100644084(UnkChargeAttack_l644084* self, const f32* from, const f32* side, f32* out);
bool fn_71006444ac(UnkQuetzoaChargeAttack_l644148* self, const UnkChargeVec_l644148* from,
                   const UnkChargeVec_l644148* dir, UnkChargeVec_l644148* out);
void* CAttack_GetPreset(UnkCancelAttack_ovb0128* self, u32 value);
void fn_7100645568(UnkEnergyWaveAttack* self, UnkVec3* pos, const f32* facing);
bool CQuetzoaEnergyWaveAttack_ComputeAimDirection(UnkEnergyWaveAttack_ovb0102* self, const UnkVec3_ovb0102* pos,
                                                  const f32* facing, UnkVec3_ovb0102* dir);

struct UnkAttackPreset_l64b228 {
    u8 pad_0x0[0x10];
    bool field_0x10;
};

// The AI component's general part (unit 2702): its owner and the mode that picks each attack's preset.
struct UnkQuetzoaAIBase_l64b228 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x1108];
    u32 mode;  // 0x1140

    // Whether an attack's preset for the current mode is on.
    bool IsEnabled(UnkEnergyWaveAttack_ovb0102* attack) const {
        return static_cast<UnkAttackPreset_l64b228*>(
                   CAttack_GetPreset(reinterpret_cast<UnkCancelAttack_ovb0128*>(attack), mode))
            ->field_0x10;
    }
};
static_assert(__builtin_offsetof(UnkQuetzoaAIBase_l64b228, mode) == 0x1140, "layout");

struct UnkQuetzoaAI_l64b228 : UnkQuetzoaAIBase_l64b228 {
    u8 pad_0x1148[0x149a0 - 0x1148];
    u8 charge[0x40];                   // 0x149a0
    UnkEnergyWaveAttack_ovb0102 wave;  // 0x149e0
};

// The same component as its attacks see it.
struct UnkQuetzoaAttacks_l64b228 {
    u8 pad_0x0[0x149e0];
    UnkEnergyWaveAttack_ovb0102 wave;  // 0x149e0
};
static_assert(__builtin_offsetof(UnkQuetzoaAI_l64b228, charge) == 0x149a0, "layout");
static_assert(__builtin_offsetof(UnkQuetzoaAI_l64b228, wave) == 0x149e0, "layout");

static inline void Clear(UnkVec3_ovb0102& v) {
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
}

// Whether the energy wave can hit from a position: its muzzle is on screen and the way to the target is clear.
static inline bool WaveHits(UnkQuetzoaAttacks_l64b228* attacks, UnkVec3_ovb0102& from, const UnkVec3_ovb0102& side,
                            UnkVec3_ovb0102& dir) {
    UnkEnergyWaveAttack_ovb0102* wave = &attacks->wave;
    fn_7100645568(reinterpret_cast<UnkEnergyWaveAttack*>(wave), reinterpret_cast<UnkVec3*>(&from), &side.x);
    return IsPositionOnScreen(g_unk_7101d47300, &from, 0, 0) &&
           CQuetzoaEnergyWaveAttack_ComputeAimDirection(wave, &from, &side.x, &dir) &&
           fn_71006457c4(wave, &from, &dir);
}

bool fn_710064b228(UnkQuetzoaAIComponent* component, const UnkVec3_ovb0102* pos) {
    UnkQuetzoaAI_l64b228* self = reinterpret_cast<UnkQuetzoaAI_l64b228*>(component);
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

    if (!self->IsEnabled(&self->wave))
        return false;
    from.x = pos->x;
    from.y = pos->y;
    from.z = pos->z;
    return WaveHits(reinterpret_cast<UnkQuetzoaAttacks_l64b228*>(component), from, side, dir);
}
