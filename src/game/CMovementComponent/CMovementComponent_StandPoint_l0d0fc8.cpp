// CMovementComponent (unit 2688): the point the component would stand on below `pos`, probed at most
// `depth` down, lifted by the shape's height.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkTU365.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

// A reference to a counted object, assigned out of line (fn_71002a5d1c).
struct UnkProbeRef_l0d0fc8 {
    base::RefCounted* ptr;

    UnkProbeRef_l0d0fc8() : ptr(nullptr) {}
    ~UnkProbeRef_l0d0fc8() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkProbeRef_l0d0fc8& operator=(const UnkProbeRef_l0d0fc8& other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
        return *this;
    }
};

// The hit the probe fills (the layout of CollisionHit, game/CollisionHit.h).
struct UnkProbeHit_l0d0fc8 {
    UnkProbeRef_l0d0fc8 object;
    UnkProbeRef_l0d0fc8 field_0x8;
    s32 id;
    base::math::Vector3 point;
    base::math::Vector3 field_0x20;
    base::math::Vector3 normal;
    u32 field_0x38;
    u32 field_0x3c;
    u32 field_0x40;

    UnkProbeHit_l0d0fc8()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          field_0x3c(0), field_0x40(0) {}
    UnkProbeHit_l0d0fc8& operator=(const UnkProbeHit_l0d0fc8& other) {
        if (this != &other) {
            object = other.object;
            field_0x8 = other.field_0x8;
            id = other.id;
            point = other.point;
            field_0x20 = other.field_0x20;
            normal = other.normal;
            field_0x38 = other.field_0x38;
            field_0x3c = other.field_0x3c;
            field_0x40 = other.field_0x40;
        }
        return *this;
    }
};
static_assert(sizeof(UnkProbeHit_l0d0fc8) == 0x48, "UnkProbeHit_l0d0fc8 layout");

struct UnkProbeShape_ovb0048 {
    u8 pad_0x0[0x60];
    f32 height;
};

struct UnkProbeOwner_ovb0048 {
    u8 pad_0x0[0x228];
    UnkProbeShape_ovb0048* shape;  // 0x228
    u8 pad_0x230[0x378 - 0x230];
    u32 collision_mask;  // 0x378
};

struct UnkProbeMovement_ovb0048 {
    u8 pad_0x0[0x30];
    UnkProbeOwner_ovb0048* owner;  // 0x30
};

// Without a shape, `pos` itself. Otherwise the floor point found below `pos` (or `pos` lowered by
// `depth` when there is none), raised by the shape's height; `found` and `out_hit` take the probe's result.
base::math::Vector3 fn_71010d0fc8(UnkProbeMovement_ovb0048* self, const base::math::Vector3* pos, f32 depth, bool* found,
                                  UnkProbeHit_l0d0fc8* out_hit) {
    UnkProbeOwner_ovb0048* owner = self->owner;
    if (!owner->shape)
        return *pos;
    void* tree = g_unk_7101d47310->field_0x608->field_0x820;
    UnkProbeHit_l0d0fc8 hit;
    u32 mask = owner->collision_mask;
    base::math::Vector3 end(pos->x, pos->y - depth, pos->z);
    if (!fn_7100d5b714(tree, mask, pos, &end, reinterpret_cast<UnkFloorRef_ovb0048*>(&hit), true, false, 0.1f)) {
        if (found)
            *found = false;
        return *pos + base::math::Vector3(0.0f, self->owner->shape->height - depth, 0.0f);
    }
    if (found)
        *found = true;
    if (out_hit)
        *out_hit = hit;
    return hit.point + base::math::Vector3(0.0f, self->owner->shape->height, 0.0f);
}
