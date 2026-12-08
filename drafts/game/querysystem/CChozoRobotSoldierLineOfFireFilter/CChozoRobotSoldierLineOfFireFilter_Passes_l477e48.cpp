// querysystem::CChozoRobotSoldierLineOfFireFilter unit: passes a candidate when the owner has no
// Chozo robot soldier AI, or when that AI finds no blocked line of fire to the candidate's position
// (raised by the owner's movement height). Names and layouts are placeholders.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharacterMovement.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::reflection::CClass;

struct UnkLineOfFire_l477e48;

// Checks the line of fire towards `pos` (fn_7100464be8).
bool fn_7100464be8(UnkLineOfFire_l477e48* self, const base::math::Vector3* pos, void* ignore, u32 flags);

struct UnkSoldierAI_l477e48 {
    virtual const CClass* vf_0x0();
    u8 pad_0x8[0x149a0];
    u8 line_of_fire[0x10];  // 0x149a8
};
static_assert(__builtin_offsetof(UnkSoldierAI_l477e48, line_of_fire) == 0x149a8, "");

struct UnkFilterActor_l477e48 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x9c[0x1f8 - 0x38 - sizeof(Transform)];
    UnkFlagged* movement;  // 0x1f8
    u8 pad_0x200[0x40];
    UnkSoldierAI_l477e48* ai;  // 0x240
};
static_assert(__builtin_offsetof(UnkFilterActor_l477e48, movement) == 0x1f8, "");
static_assert(__builtin_offsetof(UnkFilterActor_l477e48, ai) == 0x240, "");

struct UnkLineOfFireFilter_l477e48;

u32 fn_7100477e48(UnkLineOfFireFilter_l477e48* self, UnkFilterActor_l477e48* owner,
                   UnkFilterActor_l477e48* candidate) {
    bool passes = true;
    if (owner) {
        UnkSoldierAI_l477e48* ai = owner->ai;
        if (ai && fn_710009d50c(ai->vf_0x0(), fn_710046ea2c())) {
            base::math::Vector3 pos = candidate->xform.GetTranslation();
            if (owner->movement)
                pos.y = fn_7100977bec(owner->movement) + pos.y;
            if (fn_7100464be8(reinterpret_cast<UnkLineOfFire_l477e48*>(ai->line_of_fire), &pos, nullptr, 0))
                passes = false;
        }
    }
    return passes;
}
