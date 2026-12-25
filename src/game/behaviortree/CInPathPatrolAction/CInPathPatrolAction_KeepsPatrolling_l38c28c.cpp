// behaviortree::CInPathPatrolAction's unit: whether the patrol goes on although there is a target: the target is
// far enough away, or (when the target may change the path) it touches the owner's box while the owner faces away
// from it, or the AI's +0x121e flag is not 1.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/spatial/COBox2D.h"
#include "game/UnkActor.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2689.h"
#include "game/UnkVec3fOps.h"
#include "game/logic/collision/COBoxShape2D.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::spatial::COBox2D;

struct UnkRotatedShape_a48fe0;
struct UnkRotatedShapeDesc_a48fe0;

// A box as a shape on the stack.
struct UnkPatrolBoxShape_l38c28c {
    void** vtable;
    u8 body[0xd0];  // 0x8

    explicit UnkPatrolBoxShape_l38c28c(const COBox2D& box) {
        fn_7100d68324(reinterpret_cast<UnkRotatedShape_a48fe0*>(this),
                      reinterpret_cast<const UnkRotatedShapeDesc_a48fe0*>(&box));
    }
    ~UnkPatrolBoxShape_l38c28c() { fn_7100d6845c(reinterpret_cast<UnkRotatedShape_a48fe0*>(this)); }

    bool Touches(void* other) {
        return fn_7100d57ca0(reinterpret_cast<UnkLavaDropsShape_A2_b71*>(this), body, other, nullptr, 0);
    }
};

// A point projected onto the plane.
struct UnkPatrolPoint2D_l38c28c : CVector2D {
    explicit UnkPatrolPoint2D_l38c28c(const CVector3D& v) { fn_710007b430(this, &v); }
};

// The owner's facing source at +0x218: vtable slot 0x370 gives its facing direction.
struct UnkPatrolFacing_l38c28c {
    void** vtable;

    Vector3 Direction() {
        return reinterpret_cast<Vector3 (*)(UnkPatrolFacing_l38c28c*)>(vtable[0x370 / 8])(this);
    }
};

struct UnkPatrolAI_l38c28c {
    u8 pad_0x0[0x121e];
    u8 field_0x121e;
};

struct UnkInPathPatrolAction_l38c28c {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x10];
    UnkPatrolAI_l38c28c* ai;  // 0x30
    u8 pad_0x38[0x61];
    bool modify_path_if_target_near;  // 0x99
    u8 pad_0x9a[0x36];
    f32 min_distance;  // 0xd0
};
static_assert(__builtin_offsetof(UnkInPathPatrolAction_l38c28c, min_distance) == 0xd0, "layout");

static inline CVector3D Position(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

static inline Vector3 Translation(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

bool fn_710038c28c(UnkInPathPatrolAction_l38c28c* self) {
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!target)
        return false;

    u32 goesOn = LengthSq(Translation(target) - Translation(self->owner)) > self->min_distance * self->min_distance;
    if (self->modify_path_if_target_near) {
        void* body = fn_71010d7a6c(fn_7100d7c990(self->owner)->field_0x200);
        if (body && self->owner->field_0x2a0) {
            COBox2D box;
            {
                UnkPatrolPoint2D_l38c28c center(Position(self->owner));
                f32 size = self->owner->field_0x37c + self->owner->field_0x37c;
                box.center.x = center.x;
                box.center.y = center.y;
                box.axis_x = {1.0f, 0.0f};
                box.axis_y = {-0.0f, 1.0f};
                box.size = {size, size};
                box.offset = 0.0f;
                box.angle = 0.0f;
            }
            UnkPatrolBoxShape_l38c28c shape(box);
            bool touches = shape.Touches(body);

            UnkPatrolFacing_l38c28c* facing = static_cast<UnkPatrolFacing_l38c28c*>(self->owner->field_0x218);
            Vector3 toTarget = Translation(target) - Translation(self->owner);
            Vector3 direction = Normalized(toTarget);
            bool facesAway = Dot(direction, facing->Direction()) < 0.001f;
            goesOn |= touches && facesAway;
        }
    }
    return goesOn || self->ai->field_0x121e != 1;
}
