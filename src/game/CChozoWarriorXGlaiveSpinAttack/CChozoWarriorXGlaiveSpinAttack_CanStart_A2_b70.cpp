// CChozoWarriorXGlaiveSpinAttack's unit (the name from reflection): the attack can start when the base test
// fn_7100494c9c passes and the owner (+0x8) still has life (+0x1d0, +0x54 > 0); when the owner's AI
// component (+0x240) is a CChozoWarriorXAIComponent, its actor's (+0x30) y must also be at most 50 above the
// height at +0x149a4.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "types.h"

using base::reflection::CClass;

struct UnkGlaiveLife_A2_b70 {
    u8 pad_0x0[0x54];
    f32 life;
};

struct UnkGlaiveAI_A2_b70 {
    virtual const CClass* vf_0x0();
    u8 pad_0x8[0x28];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0x149a4 - 0x38];
    f32 height;  // 0x149a4
};

struct UnkGlaiveOwner_A2_b70 {
    u8 pad_0x0[0x1d0];
    UnkGlaiveLife_A2_b70* life;  // 0x1d0
    u8 pad_0x1d8[0x68];
    UnkGlaiveAI_A2_b70* ai;  // 0x240
};

struct UnkGlaiveSpinAttack_A2_b70 {
    u8 pad_0x0[0x8];
    UnkGlaiveOwner_A2_b70* owner;
};

struct UnkGlaiveSpinAttack;  // the same attack, as the base check's file lays it out
u32 fn_7100494c9c(UnkGlaiveSpinAttack* self, void* arg, u32 mode);  // 0 or 1; the original tests bit 0

// `arg` and `mode` (x1, w2) reach the base check untouched in the original (tools/forwarded_args.py).
bool CChozoWarriorXGlaiveSpinAttack_CheckBaseOwnerAliveAndHeightLimit(UnkGlaiveSpinAttack_A2_b70* self, void* arg, u32 mode) {
    if (!(fn_7100494c9c(reinterpret_cast<UnkGlaiveSpinAttack*>(self), arg, mode) & 1))
        return false;
    UnkGlaiveOwner_A2_b70* owner = self->owner;
    if (owner->life && !(owner->life->life > 0.0f))
        return false;
    UnkGlaiveAI_A2_b70* ai = owner->ai;
    if (!ai || !fn_710009d50c(ai->vf_0x0(), fn_710048db44()))
        return true;
    return !(ai->actor->field_0x54 > ai->height + 50.0f);
}
