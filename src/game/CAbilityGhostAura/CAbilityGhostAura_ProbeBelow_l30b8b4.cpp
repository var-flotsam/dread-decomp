// CAbilityGhostAura unit: probes straight down from the given point with the owner's movement (slot 0x2a8 of
// the object at +0x200 of the owner's actor); true when the probe hits something whose record has a link at
// +0x10 and fn_71010d9638 does not accept the hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "game/CAbilityGhostAura.h"
#include "game/CCharacterMovement.h"
#include "game/UnkTU2689.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector3D;

struct UnkHitObject_l30b8b4 : base::RefCounted {
    void* field_0x10;
};

struct UnkHitRef_l30b8b4 {
    UnkHitObject_l30b8b4* ptr;

    UnkHitRef_l30b8b4() : ptr(nullptr) {}
    ~UnkHitRef_l30b8b4() {
        if (UnkHitObject_l30b8b4* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkHitVec_l30b8b4 {
    f32 x, y, z;
    UnkHitVec_l30b8b4(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkCollisionHit_l30b8b4 {
    UnkHitRef_l30b8b4 object;
    UnkHitRef_l30b8b4 field_0x8;
    s32 id;
    UnkHitVec_l30b8b4 point;
    UnkHitVec_l30b8b4 field_0x20;
    UnkHitVec_l30b8b4 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l30b8b4()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};

struct UnkMovement_l30b8b4 {
    void** vtable;
    u8 pad_0x8[0x3c8];
    u32 collision_mask;  // 0x3d0

    UnkCharacterMovement* vf_0x2a8() {
        return reinterpret_cast<UnkCharacterMovement* (*)(UnkMovement_l30b8b4*)>(vtable[0x2a8 / 8])(this);
    }
};

struct UnkGhostAuraActor_l30b8b4 {
    u8 pad_0x0[0x200];
    UnkMovement_l30b8b4* movement;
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
                         UnkCollisionHit_l30b8b4* hit, const base::math::Vector3& direction) {
    return fn_7100977e50(character, -0.3f, 20.0f, 3.4028235e38f, 0.0f, mask, pos, out_point,
                         reinterpret_cast<UnkCollisionHit*>(hit), reinterpret_cast<const CVector3D*>(&direction));
}

// The movement of the owner's actor, or null when there is none.
static inline UnkMovement_l30b8b4* Movement(const UnkGhostAura_l30b8b4* self) {
    UnkGhostAuraOwner_l30b8b4* owner = self->owner;
    if (!owner || !owner->actor)
        return nullptr;
    return owner->actor->movement;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_710030b8b4(UnkSelf_710030c0c0* self, void* a2, void* zero) {
    UnkMovement_l30b8b4* movement = Movement(reinterpret_cast<const UnkGhostAura_l30b8b4*>(self));
    UnkCharacterMovement* character = movement ? movement->vf_0x2a8() : nullptr;
    UnkCollisionHit_l30b8b4 hit;
    bool blocked = false;
    if (character &&
        Probe(character, movement->collision_mask, static_cast<const CVector3D*>(a2), static_cast<CVector3D*>(zero), &hit,
              base::math::Vector3(0.0f, -1.0f, 0.0f))) {
        if (hit.object.ptr && hit.object.ptr->field_0x10) {
            u64 out = 0;
            blocked = !fn_71010d9638(reinterpret_cast<UnkMove_b152*>(movement),
                                     reinterpret_cast<UnkHitInfo_b152*>(&hit), &out);
        }
    }
    return blocked;
}
