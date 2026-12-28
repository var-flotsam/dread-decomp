// CSamusStandMovementState::CParams' unit: whether the shape, swept back against its velocity, meets a wall
// it is moving into, and whether the animation's root motion still pushes into it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/CAbilityShinespark.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/UnkGameManager.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkShape.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "types.h"

struct UnkMovement2_ovb0048;
void fn_71010d2c5c(UnkMovement2_ovb0048* self, base::math::Vector3* out);

struct UnkHitObj_l9b4b50 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;
};

struct UnkHitRef_l9b4b50 {
    UnkHitObj_l9b4b50* ptr;

    UnkHitRef_l9b4b50() : ptr(nullptr) {}
    ~UnkHitRef_l9b4b50() {
        if (UnkHitObj_l9b4b50* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

struct UnkHitVec_l9b4b50 {
    f32 x, y, z;
    UnkHitVec_l9b4b50(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkCollisionHit_l9b4b50 {
    UnkHitRef_l9b4b50 object;
    UnkHitRef_l9b4b50 field_0x8;
    s32 id;
    UnkHitVec_l9b4b50 point;
    UnkHitVec_l9b4b50 field_0x20;
    UnkHitVec_l9b4b50 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l9b4b50()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};

struct UnkSweepQuery_l9b4b50 {
    void** vtable;
    UnkCollisionHit_l9b4b50 hit;
    bool field_0x50;

    UnkSweepQuery_l9b4b50() {
        vtable = g_unk_7101a23590 + 2;
        field_0x50 = false;
    }
    ~UnkSweepQuery_l9b4b50() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkOwner_l9b4b50 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x78[0x220 - 0x38 - sizeof(Transform)];
    UnkStateSet_1441* animation;  // 0x220
};
static_assert(__builtin_offsetof(UnkOwner_l9b4b50, animation) == 0x220, "layout");

struct UnkMovement_l9b4b50 {
    u8 pad_0x0[0x40];
    base::math::Vector3 velocity;  // 0x40
    u8 pad_0x4c[0x7c - 0x4c];
    f32 field_0x7c;
    u8 pad_0x80[0x3c8 - 0x80];
    u32 mask;  // 0x3c8
};

struct UnkParams_l9b4b50 {
    u8 pad_0x0[0x30];
    UnkOwner_l9b4b50* owner;        // 0x30
    UnkMovement_l9b4b50* movement;  // 0x38
};

// Whether `a` and `b` have strictly opposite signs.
static inline bool Opposite(f32 a, f32 b) { return (a > 0.0f && b < 0.0f) || (a < 0.0f && b > 0.0f); }

static inline bool Steep(f32 v) { return v > 0.9f || v < -0.9f; }

static inline UnkMatrix44_7100078c9c TranslationMatrix(base::math::Vector3 position) {
    return BuildTranslationMatrixFromVec3(position);
}

struct UnkStandState_ovb0103;

bool fn_71009b4b50(UnkStandState_ovb0103* state, bool* animation_blocked) {
    UnkParams_l9b4b50* self = reinterpret_cast<UnkParams_l9b4b50*>(state);
    base::math::Vector3 velocity = self->movement->velocity;
    bool result = false;
    if (self->movement->field_0x7c == 0.0f) {
        if (UnkShape* body = fn_7100976588(reinterpret_cast<UnkFlagged*>(self->movement))) {
            UnkGameManagerSub_0x608* collision = g_unk_7101d47310->field_0x608;
            UnkTree* tree = collision ? static_cast<UnkTree*>(collision->field_0x820) : nullptr;
            UnkSweepQuery_l9b4b50 query;
            base::math::Vector3 position = self->owner->xform.GetTranslation();
            u32 mask = self->movement->mask;
            UnkShape* shape = reinterpret_cast<UnkShape*>(body->field_0x158);
            // From one step back, over 31 steps of the velocity.
            bool hit;
            {
                UnkMatrix44_7100078c9c xf = TranslationMatrix(position - velocity);
                base::math::CVector2D delta;
                base::math::CVector2D step;
                fn_710007b430(&step, reinterpret_cast<const base::math::CVector3D*>(&velocity));
                delta.x = step.x * 31.0f;
                delta.y = step.y * 31.0f;
                hit = SweepShapeAgainstCollisionTree(tree, mask, shape, reinterpret_cast<const UnkMtx44*>(&xf),
                                                     reinterpret_cast<const Vec2*>(&delta), &query, false);
            }
            if (hit) {
                if (Steep(query.hit.normal.x) && Opposite(query.hit.normal.x, velocity.x) &&
                    Steep(query.hit.field_0x20.x)) {
                    UnkStateSet_1441* animation = self->owner->animation;
                    if (!animation || fn_7101179870(animation)) {
                        base::math::Vector3 motion(0.0f, 0.0f, 0.0f);
                        fn_71010d2c5c(reinterpret_cast<UnkMovement2_ovb0048*>(self->movement), &motion);
                        if (!Opposite(motion.x, velocity.x))
                            result = true;
                    } else {
                        *animation_blocked = true;
                        result = true;
                    }
                }
            }
        }
    }
    return result;
}
