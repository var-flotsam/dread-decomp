// CGrappleBeamComponent unit: attaches the beam to a grapple point it hit, tells the hit collider's owner, and
// points the beam from the owner towards the point's anchor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CGrappleBeamComponent.h"
#include "game/UnkSmOwner_b60.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkGrappleBeamHit_ovb0047;
struct UnkGrappleHitData_ovb0047;
struct UnkTarget1449;

void fn_710081c584(UnkSmOwner_b60<0x480>* self, void* point);
ReflectedObject* fn_710081c4a8(void* owner);

struct UnkGrappleOwner_l81c220 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
};

struct UnkGrappleLink_l81c220 {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkGrappleBeam_l81c220 {
    u8 pad_0x0[0x30];
    UnkGrappleOwner_l81c220* owner;  // 0x30
    u8 pad_0x38[8];
    f32 dirX;  // 0x40
    f32 dirY;  // 0x44
    f32 dirZ;  // 0x48
    u8 pad_0x4c[0x230 - 0x4c];
    UnkGrappleLink_l81c220* link;  // 0x230
    u8 pad_0x238[0x538 - 0x238];
    f32 length;  // 0x538
    u8 pad_0x53c[4];
    f32 maxLength;  // 0x540
    u8 pad_0x544[0x714 - 0x544];
    bool done;  // 0x714
};
static_assert(__builtin_offsetof(UnkGrappleBeam_l81c220, done) == 0x714, "layout");

struct UnkGrappleHitRef_l81c220 {
    u8 pad_0x0[0x10];
    ReflectedObject* object;  // 0x10
};
struct UnkGrappleHitRefs_l81c220 {
    u8 pad_0x0[0x10];
    UnkGrappleHitRef_l81c220* ref;  // 0x10
};
struct UnkGrappleHit_l81c220 {
    UnkGrappleHitRefs_l81c220* ref;
};

struct UnkGrapplePoint_l81c220 {
    void** vtable;
    bool CanAttach(void* link, UnkGrappleHit_l81c220* hit) {
        return reinterpret_cast<bool (*)(UnkGrapplePoint_l81c220*, void*, UnkGrappleHit_l81c220*)>(
            vtable[0x180 / 8])(this, link, hit);
    }
    base::math::Vector3 Anchor(UnkGrappleHit_l81c220* hit) {
        return reinterpret_cast<base::math::Vector3 (*)(UnkGrapplePoint_l81c220*, UnkGrappleHit_l81c220*)>(
            vtable[0x190 / 8])(this, hit);
    }
};

struct UnkGrappleCollider_l81c220 {
    u8 pad_0x0[0x18];
    void* owner;  // 0x18
};

struct UnkGrappleTarget_l81c220 {
    void** vtable;
    void OnGrappled(UnkGrappleHit_l81c220* hit) {
        reinterpret_cast<void (*)(UnkGrappleTarget_l81c220*, UnkGrappleHit_l81c220*)>(vtable[0x1c0 / 8])(this, hit);
    }
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710081c220(UnkGrappleBeamHit_ovb0047* beamHit, UnkGrappleHitData_ovb0047* hitData, ReflectedObject* pointObject) {
    UnkGrappleBeam_l81c220* self = reinterpret_cast<UnkGrappleBeam_l81c220*>(beamHit);
    UnkGrappleHit_l81c220* hit = reinterpret_cast<UnkGrappleHit_l81c220*>(hitData);
    UnkGrapplePoint_l81c220* point = reinterpret_cast<UnkGrapplePoint_l81c220*>(pointObject);

    if (point->CanAttach(self->link ? self->link->field_0x10 : nullptr, hit)) {
        ReflectedObject* object = hit->ref->ref->object;
        UnkGrappleCollider_l81c220* collider =
            fn_710009d50c(object->refl_GetDynamicClass(), fn_710085fc44())
                ? reinterpret_cast<UnkGrappleCollider_l81c220*>(object)
                : nullptr;
        if (ReflectedObject* found = fn_710081c4a8(collider->owner))
            reinterpret_cast<UnkGrappleTarget_l81c220*>(found)->OnGrappled(hit);

        base::math::Vector3 anchor = point->Anchor(hit);
        UnkGrappleOwner_l81c220* owner = self->owner;
        f32 ox = owner->x, oy = owner->y, oz = owner->z;
        f32 dx = anchor.x - ox;
        f32 dy = anchor.y - oy;
        f32 dz = anchor.z - oz;
        f32 lengthSq = dx * dx + dy * dy + dz * dz;
        if (lengthSq > 1e-5f) {
            f32 length = __builtin_sqrtf(lengthSq);
            f32 inv = 1.0f / length;
            self->length = length;
            self->maxLength = length;
            self->dirX = dx * inv;
            self->dirY = dy * inv;
            self->dirZ = dz * inv;
        }
        if (!fn_710081b0d0(reinterpret_cast<UnkTarget1449*>(self), false)) {
            fn_710081c584(reinterpret_cast<UnkSmOwner_b60<0x480>*>(self), point);
            return;
        }
    }
    self->done = true;
}
