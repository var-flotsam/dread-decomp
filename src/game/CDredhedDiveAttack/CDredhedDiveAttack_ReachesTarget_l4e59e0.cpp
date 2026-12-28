// CDredhedDiveAttack's unit: whether the target is in a 300 by 50 box set 150 ahead of a point of the owner's
// model and, unless the attack's flag at +0x34 is set, has an animation that is not a floor slide.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkBox2D.h"
#include "game/UnkCollisionShape.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/CAABoxShape2D.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;

struct UnkHitRef_l4e59e0 {
    WeakHandle* ptr;

    UnkHitRef_l4e59e0() : ptr(nullptr) {}
    ~UnkHitRef_l4e59e0() {
        if (WeakHandle* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

struct UnkHitVec_l4e59e0 {
    f32 x, y, z;

    UnkHitVec_l4e59e0(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkCollisionHit_l4e59e0 {
    UnkHitRef_l4e59e0 object;
    UnkHitRef_l4e59e0 field_0x8;
    s32 id;
    UnkHitVec_l4e59e0 point;
    UnkHitVec_l4e59e0 field_0x20;
    UnkHitVec_l4e59e0 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l4e59e0()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};

// The hit a collision test reports.
struct UnkHitQuery_l4e59e0 {
    void** vtable;
    UnkCollisionHit_l4e59e0 hit;

    UnkHitQuery_l4e59e0() : vtable(g_unk_7101a20ed8 + 2) {}
    ~UnkHitQuery_l4e59e0() { vtable = g_unk_7101a20ed8 + 2; }
};
static_assert(sizeof(UnkHitQuery_l4e59e0) == 0x50, "UnkHitQuery_l4e59e0 layout");

void fn_7100d5e260(UnkCollisionShape* shape, const base::math::Matrix44* xf, const UnkBox2D* box);

// The shape built for a box under a transform, destroyed with it.
struct UnkBoxShape_l4e59e0 {
    UnkCollisionShape shape;

    UnkBoxShape_l4e59e0(const Matrix44* transform, const UnkBox2D* box) { fn_7100d5e260(&shape, transform, box); }
    ~UnkBoxShape_l4e59e0() { fn_7100d5e2c8(&shape); }
};

struct UnkDredhedDiveAttack_l4e59e0 {
    void* vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x34 - 0x10];
    bool field_0x34;
};

static inline f32 Sign(f32 v) {
    return (f32)((v > 0.0f) - (v < 0.0f));
}

static inline void SetIdentity(Matrix44* m) {
    *m = Matrix44{};
    m->m[15] = 1.0f;
    m->m[10] = 1.0f;
    m->m[5] = 1.0f;
    m->m[0] = 1.0f;
}

bool fn_71004e59e0(UnkDredhedDiveAttack_l4e59e0* self) {
    Matrix44 transform;
    SetIdentity(&transform);
    u64 point = 0x5593c6788b4efe5bull;
    fn_71011735e8(static_cast<UnkEntity*>(self->owner->field_0x228), &point, &transform, 0);
    UnkActor* target = fn_7100d7c990(self->owner);
    CVector2D center;
    {
        CVector3D position = {transform.m[3], transform.m[7], transform.m[11]};
        fn_710007b430(&center, &position);
    }
    base::math::CopyMatrix(&transform, g_unk_7101a1a680);

    center.x += Sign(fn_710002614c(reinterpret_cast<const Matrix44*>(self->owner->field_0x38)).m[2]) * 150.0f;
    UnkBox2D box = {center.x - 150.0f, center.y - 25.0f, center.x + 150.0f, center.y + 25.0f};
    UnkBoxShape_l4e59e0 shape(&transform, &box);
    if (void* body = fn_71010d7a6c(static_cast<UnkPlayerMovementCache*>(target->field_0x200))) {
        UnkHitQuery_l4e59e0 query;
        if (fn_7100d57ca0(reinterpret_cast<UnkLavaDropsShape_A2_b71*>(&shape), &transform, body, &query, 0)) {
            auto* animation = static_cast<UnkAnimationComponent*>(target->field_0x220);
            if (self->field_0x34 || (animation && !fn_710117b348(animation, fn_7100cf919c())))
                return true;
        }
    }
    return false;
}
