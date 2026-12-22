// Unit 1442 of tools/tu_map.py: refreshes the owner's ground AI, then either probes the ground along the
// owner's down axis (char-class AI in mode 2) and keeps the hit, or checks the movement's velocity against
// the current track edge and flips the direction when it disagrees. Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharacterMovement.h"
#include "game/UnkPolygon108.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU55.h"
#include "game/UnkXformNode.h"
#include "game_s2/UnkRefObject.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkCharacterMovement;
struct UnkCollisionHit;
struct UnkEntityCollided;
struct UnkGroundAI_ovb0146;
struct UnkUnit1442Step;

void fn_7101110030(UnkGroundAI_ovb0146* self);
u32 fn_71001186d8(const UnkPolygon108* poly, u32 index, const base::math::CVector2D* v);
void fn_710096eee8(UnkUnit1442Step* self);

// A counted reference released through the object's virtual 0x10.
struct UnkRef_l96b098 {
    UnkRefObject* ptr;

    UnkRef_l96b098() : ptr(nullptr) {}
    ~UnkRef_l96b098() {
        if (UnkRefObject* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

struct UnkHitVec_l96b098 : CVector3D {
    UnkHitVec_l96b098() : CVector3D{0.0f, 0.0f, 0.0f} {}
};

// The collision hit fn_7100977e50 fills in (0x48 bytes).
struct UnkHit_l96b098 {
    UnkRef_l96b098 object;
    UnkRef_l96b098 field_0x8;
    s32 id;
    UnkHitVec_l96b098 point;  // 0x14
    UnkHitVec_l96b098 field_0x20;
    UnkHitVec_l96b098 normal;  // 0x2c
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkHit_l96b098() : id(-1), field_0x38(0), flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkHit_l96b098) == 0x48, "layout");

struct UnkCharClassAI_l96b098 : base::reflection::ReflectedObject {
    u8 pad_0x8[0xe4];
    s32 mode;  // 0xec
};

struct UnkGroundAI_l96b098 {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* component;  // 0x10
    u8 pad_0x18[0x50];
    UnkPolygon108 track;  // 0x68
};

struct UnkOwner_l96b098 {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
    u8 pad_0x9c[0x240 - 0x38 - sizeof(Transform)];
    UnkGroundAI_l96b098* ai;  // 0x240
};

struct UnkMovement_l96b098 {
    void** vtable;
    u8 pad_0x8[0x120];
    WeakHandle* field_0x128;
    u8 pad_0x130[0xc];
    CVector3D field_0x13c;
    u8 pad_0x148[0x3d0 - 0x148];
    u32 mask;  // 0x3d0
    u8 pad_0x3d4[0x1c11 - 0x3d4];
    bool active;  // 0x1c11

    UnkCharacterMovement* vf_0x2a8() {
        return reinterpret_cast<UnkCharacterMovement* (*)(UnkMovement_l96b098*)>(vtable[0x2a8 / 8])(this);
    }
    void vf_0x218(UnkHit_l96b098* hit) {
        reinterpret_cast<void (*)(UnkMovement_l96b098*, UnkHit_l96b098*)>(vtable[0x218 / 8])(this, hit);
    }
    base::math::Vector3 vf_0x370() {
        return reinterpret_cast<base::math::Vector3 (*)(UnkMovement_l96b098*)>(vtable[0x370 / 8])(this);
    }
};

struct UnkTrack_l96b098 {
    u8 pad_0x0[0x30];
    UnkOwner_l96b098* owner;  // 0x30
    UnkMovement_l96b098* movement;  // 0x38
    u8 pad_0x40[0x49];
    u8 reversed;  // 0x89
    u8 pad_0x8a[2];
    CVector2D field_0x8c;  // 0x8c
    u8 pad_0x94[8];
    u32 index;  // 0x9c
    u8 pad_0xa0[8];
    u8 swapping;  // 0xa8
    u8 pad_0xa9[0x53];
    CVector2D field_0xfc;  // 0xfc
    u8 pad_0x104[0xca4 - 0x104];
    u8 enabled;  // 0xca4
};

// Sets a track direction from a 3D vector.
static inline void SetDirection(const CVector3D& v, CVector2D& out) {
    fn_710007b444(&out, reinterpret_cast<const UnkVec3*>(&v));
}

// Probes the ground below the owner and hands a hit to the movement.
static inline void ProbeGround(UnkTrack_l96b098* self, const base::math::Vector3& pos,
                               const base::math::Vector3& dir, UnkHit_l96b098& hit) {
    UnkCharacterMovement* probe = self->movement->vf_0x2a8();
    if (fn_7100977e50(probe, 1.0f, 50.0f, 3.4028235e38f, 0.0f, self->movement->mask,
                      reinterpret_cast<const CVector3D*>(&pos), nullptr, reinterpret_cast<UnkCollisionHit*>(&hit),
                      reinterpret_cast<const CVector3D*>(&dir))) {
        self->movement->vf_0x218(&hit);
        CVector2D point;
        fn_710007b430(&point, &hit.point);
        self->field_0x8c.x = point.x;
        self->field_0x8c.y = point.y;
        SetDirection(hit.normal, self->field_0xfc);
    }
}

void fn_710096b098(UnkTrack_l96b098* self) {
    fn_7101110030(reinterpret_cast<UnkGroundAI_ovb0146*>(self->owner->ai));
    base::reflection::ReflectedObject* component = self->owner->ai->component;
    UnkCharClassAI_l96b098* char_ai = static_cast<UnkCharClassAI_l96b098*>(
        fn_710009d50c(component->refl_GetDynamicClass(), fn_7100408b2c()) ? component : nullptr);
    if (char_ai->mode == 2) {
        UnkHit_l96b098 hit;
        const base::math::Matrix44& m = self->owner->transform.GetMatrix();
        base::math::Vector3 dir(-m.m[1], -m.m[5], -m.m[9]);
        base::math::Vector3 pos = fn_7100d7c7a0(reinterpret_cast<UnkEntityCollided*>(self->owner));
        if (self->movement)
            ProbeGround(self, pos, dir, hit);
        self->swapping = 0;
        return;
    }

    UnkMovement_l96b098* movement = self->movement;
    if (movement->field_0x128 && movement->field_0x128->target) {
        SetDirection(movement->field_0x13c, self->field_0x8c);
        movement = self->movement;
    }
    if (!movement->active || !self->enabled)
        return;
    base::math::Vector3 velocity = movement->vf_0x370();
    UnkGroundAI_l96b098* ai = self->owner->ai;
    u32 count = ai->track.count;
    if (count == 0 || count <= self->index)
        return;
    bool ahead;
    if (self->swapping) {
        CVector2D edge = self->field_0xfc;
        CVector2D flat;
        fn_710007b430(&flat, reinterpret_cast<const CVector3D*>(&velocity));
        ahead = edge.y * flat.x - edge.x * flat.y >= 0.0f;
    } else {
        CVector2D flat;
        flat.x = velocity.x;
        flat.y = velocity.y;
        u32 side = fn_71001186d8(&ai->track, self->index, &flat);
        if (side == 2)
            return;
        ahead = side == 0;
    }
    if (ahead == self->reversed)
        return;
    fn_710096eee8(reinterpret_cast<UnkUnit1442Step*>(self));
}
