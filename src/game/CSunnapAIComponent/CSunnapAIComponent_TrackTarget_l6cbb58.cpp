// CSunnapAIComponent unit: after the base update, leans the owner toward the target. A circle cast from the owner finds
// the target; when the hit is within a quarter turn of the owner's up axis its signed angle becomes the lean weight.
// While the attack is not playing, a second, narrower circle has to hit as well, and that starts the attack.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/RefCounted.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAnimationComponent.h"
#include "game/CFrozenComponent.h"
#include "game/CLifeComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkGameManager.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;

struct UnkWeightTarget_b46a3;
struct UnkWeightKey_b46a3;
extern UnkWeightKey_b46a3 g_unk_710164a798;
void fn_71006cc484(UnkWeightTarget_b46a3* target, const UnkWeightKey_b46a3* key, f32 weight);

struct UnkHitRef_l6cbb58 {
    base::RefCounted* ptr;

    UnkHitRef_l6cbb58() : ptr(nullptr) {}
    ~UnkHitRef_l6cbb58() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkCollisionHit_l6cbb58 {
    UnkHitRef_l6cbb58 object;
    UnkHitRef_l6cbb58 field_0x8;
    s32 id;
    Vector3 point;
    Vector3 field_0x20;
    Vector3 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l6cbb58()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};

// The query's callback object: the closest hit so far and the point the shape is cast from.
struct UnkCastQuery_l6cbb58 {
    void** vtable;
    UnkCollisionHit_l6cbb58 hit;
    bool field_0x50;
    u32 field_0x54;
    Vector3 origin;
    u64 field_0x68;

    explicit UnkCastQuery_l6cbb58(const Vector3& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin = o;
        field_0x68 = 0;
    }
    ~UnkCastQuery_l6cbb58() { vtable = g_unk_7101a20ed8 + 2; }
};
static_assert(sizeof(UnkCastQuery_l6cbb58) == 0x70, "layout");

struct UnkSunnapAI_l6cbb58 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

static inline Transform* XformOf(UnkActor* actor) {
    return reinterpret_cast<Transform*>(actor->field_0x38);
}

static inline Vector3 Position(UnkActor* actor) {
    return XformOf(actor)->GetTranslation();
}

// The up (y) and forward (z) axes of an actor.
static inline Vector3 Up(UnkActor* actor) {
    const base::math::Matrix44& m = XformOf(actor)->GetMatrix();
    return Vector3(m.m[1], m.m[5], m.m[9]);
}
static inline Vector3 Forward(UnkActor* actor) {
    const base::math::Matrix44& m = XformOf(actor)->GetMatrix();
    return Vector3(m.m[2], m.m[6], m.m[10]);
}

// The angle between two vectors.
inline f32 Angle_l6cbb58(const Vector3& a, const Vector3& b) {
    f32 cosine = Dot(a, b) / (Length(a) * Length(b));
    if (cosine >= 1.0f)
        return 0.0f;
    if (cosine <= -1.0f)
        return 3.14159274f;
    return acosf(cosine);
}

static inline f32 Sign(f32 value) {
    return static_cast<f32>((value > 0.0f) - (value < 0.0f));
}

static inline f32 Lerp(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    return from * (1.0f - t) + to * t;
}

void fn_71006cbb58(UnkSunnapAI_l6cbb58* self, f32 dt) {
    const f32 quarter_turn = 1.57079637f;
    const u64 track = 0xf4061ff25a2163d6;
    const u64 attack = 0x3d464a66bf139712;

    fn_7100369c44(reinterpret_cast<UnkSelf_7100369c44*>(self), dt);
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!target)
        return;
    if (self->owner->field_0x2c8 && fn_71007f9f20(self->owner->field_0x2c8))
        return;
    auto* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    void* body = fn_71010d7a6c(target->field_0x200);
    if (!animation)
        return;
    bool attacking = fn_710117b348(animation, fn_7100ceda9c());
    if (!body || attacking)
        return;
    if (fn_7100df5740(g_unk_7101d47310))
        return;

    CStrId action = *fn_7101177ae8(animation, track);
    CLifeComponent* life = target->field_0x1c0;
    u64 playing = action.data->Key();
    if (life && playing != attack && !fn_7101161088(life)) {
        UnkMatrix44_7100078c9c place = BuildTranslationMatrixFromVec3(Position(self->owner));
        UnkLavaDropsShape_A2_b71 reach(&g_unk_710164779c, 300.0f);
        UnkCastQuery_l6cbb58 query(Position(self->owner));
        if (fn_7100d57ca0(&reach, &place, body, &query, 0)) {
            Vector3 direction = Normalized(query.hit.point - Position(self->owner));
            f32 angle = Angle_l6cbb58(direction, Up(self->owner));
            if (!(angle > quarter_turn)) {
                f32 lean = -(angle * Sign(Dot(direction, Forward(self->owner))));
                // The attack reaches less far to the sides.
                f32 radius = Lerp(170.0f, 100.0f, fabsf(lean) / quarter_turn);
                UnkLavaDropsShape_A2_b71 near_reach(&g_unk_710164779c, radius);
                UnkCastQuery_l6cbb58 near_query(Position(self->owner));
                if (fn_7100d57ca0(&near_reach, &place, body, &near_query, 0)) {
                    fn_71006cc484(reinterpret_cast<UnkWeightTarget_b46a3*>(animation->field_0x80), &g_unk_710164a798,
                                  lean);
                    base::reflection::UnkReflTypeIdArg mode;
                    mode.id = 0;
                    base::reflection::UnkReflTypeIdArg mask;
                    mask.id = base::global::timeline::AllLayers().bits;
                    CAnimationComponent_SendActionToTrack(animation, attack, track, &mode, &g_action_blend_time_default,
                                                          &g_anim_time_ref_start, &mask);
                }
            }
        }
    } else if (action.data->Key() == attack) {
        UnkMatrix44_7100078c9c place = BuildTranslationMatrixFromVec3(Position(self->owner));
        UnkLavaDropsShape_A2_b71 reach(&g_unk_710164779c, 300.0f);
        UnkCastQuery_l6cbb58 query(Position(self->owner));
        if (fn_7100d57ca0(&reach, &place, body, &query, 0)) {
            Vector3 direction = Normalized(query.hit.point - Position(self->owner));
            f32 angle = Angle_l6cbb58(direction, Up(self->owner));
            if (!(angle > quarter_turn)) {
                f32 lean = -(angle * Sign(Dot(direction, Forward(self->owner))));
                fn_71006cc484(reinterpret_cast<UnkWeightTarget_b46a3*>(animation->field_0x80), &g_unk_710164a798, lean);
            }
        }
    }
}
