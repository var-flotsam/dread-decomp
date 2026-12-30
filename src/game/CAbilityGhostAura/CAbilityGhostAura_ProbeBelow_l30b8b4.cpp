// CAbilityGhostAura unit: probes straight down from the given point with the owner's movement (slot 0x2a8 of
// the object at +0x200 of the owner's actor); true when the probe hits something whose record has a link at
// +0x10 and fn_71010d9638 does not accept the hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "game/CAbilityGhostAura.h"
#include "game/CCharacterMovement.h"
#include "game/UnkCharacterMovementSlots.h"
#include "game/UnkCollisionHit_l64b884.h"
#include "game/UnkTU2689.h"
#include "game/UnkXformNode.h"
#include "reflected/CCharacterMovement.h"
#include "types.h"

using base::math::CVector3D;

struct UnkHitObject_l30b8b4 : base::RefCounted {
    void* field_0x10;
};

struct UnkGhostAuraActor_l30b8b4 {
    u8 pad_0x0[0x200];
    CCharacterMovement* movement;
};

struct UnkGhostAuraOwner_l30b8b4 {
    u8 pad_0x0[0x30];
    UnkGhostAuraActor_l30b8b4* actor;
};

struct UnkGhostAura_l30b8b4 {
    u8 pad_0x0[0xc0];
    UnkGhostAuraOwner_l30b8b4* owner;
};

// Sweeps the character from `pos` along `direction`; whether something is hit.
static inline bool Probe(UnkCharacterMovement* character, u32 mask, const CVector3D* pos, CVector3D* out_point,
                         UnkCollisionHit_l64b884* hit, const base::math::Vector3& direction) {
    return fn_7100977e50(character, -0.3f, 20.0f, 3.4028235e38f, 0.0f, mask, pos, out_point,
                         reinterpret_cast<UnkCollisionHit*>(hit), reinterpret_cast<const CVector3D*>(&direction));
}

// The movement of the owner's actor, or null when there is none.
static inline CCharacterMovement* Movement(const UnkGhostAura_l30b8b4* self) {
    UnkGhostAuraOwner_l30b8b4* owner = self->owner;
    if (!owner || !owner->actor)
        return nullptr;
    return owner->actor->movement;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_710030b8b4(UnkSelf_710030c0c0* self, void* a2, void* zero) {
    CCharacterMovement* movement = Movement(reinterpret_cast<const UnkGhostAura_l30b8b4*>(self));
    UnkCharacterMovement* character = movement ? CallSlot0x2a8(movement) : nullptr;
    UnkCollisionHit_l64b884 hit;
    bool blocked = false;
    if (character &&
        Probe(character, movement->ground_mask, static_cast<const CVector3D*>(a2), static_cast<CVector3D*>(zero), &hit,
              base::math::Vector3(0.0f, -1.0f, 0.0f))) {
        if (hit.object.ptr && reinterpret_cast<UnkHitObject_l30b8b4*>(hit.object.ptr)->field_0x10) {
            u64 out = 0;
            blocked = !fn_71010d9638(reinterpret_cast<UnkMove_b152*>(movement),
                                     reinterpret_cast<UnkHitInfo_b152*>(&hit), &out);
        }
    }
    return blocked;
}
