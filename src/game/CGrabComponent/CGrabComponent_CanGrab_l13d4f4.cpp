// CGrabComponent unit (unit 2709): whether a grab request accepts another actor, from the two actors'
// facing, the boss AI's flag, the grab bone's offset bounds, the ground flags and the drop depths.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkMtx44_b46a2.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkAnimActionSetsOwner;
struct UnkProbeMovement_ovb0048;
struct UnkGrabComponent_ovb0057;
struct UnkGrabRequest_ovb0057;
struct UnkGrabActor_ovb0057;

f32 fn_71010d0e88(UnkProbeMovement_ovb0048* self, const base::math::Vector3* pos, f32 depth);

struct UnkGrabMovement_l13d4f4 {
    u8 pad_0x0[0xf9];
    bool on_ground;  // 0xf9
};

struct UnkBossCharClass_l13d4f4 : ReflectedObject {
    u8 pad_0x8[0x518];
    bool field_0x520;
};
static_assert(__builtin_offsetof(UnkBossCharClass_l13d4f4, field_0x520) == 0x520, "layout");

struct UnkBossAI_l13d4f4 : ReflectedObject {
    u8 pad_0x8[0x8];
    ReflectedObject* char_class;  // 0x10
};

struct UnkGrabActor_l13d4f4 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38 (its translation column at +0x44, +0x54, +0x64)
    u8 pad_0x78[0x178];
    UnkGrabMovement_l13d4f4* movement;  // 0x1f0
    u8 pad_0x1f8[0x28];
    UnkAnimActionSetsOwner* anim;  // 0x220
    u8 pad_0x228[0x18];
    ReflectedObject* ai;  // 0x240
};
static_assert(__builtin_offsetof(UnkGrabActor_l13d4f4, movement) == 0x1f0, "layout");
static_assert(__builtin_offsetof(UnkGrabActor_l13d4f4, anim) == 0x220, "layout");
static_assert(__builtin_offsetof(UnkGrabActor_l13d4f4, ai) == 0x240, "layout");

struct UnkGrabComponent_l13d4f4 {
    u8 pad_0x0[0x30];
    UnkGrabActor_l13d4f4* owner;  // 0x30
};

struct UnkGrabRequest_l13d4f4 {
    u8 pad_0x0[0x10];
    CStrId action;         // 0x10
    CStrId linked_action;  // 0x18
    u8 pad_0x20[0x9];
    u8 mode;  // 0x29: 1 turns the request off
};

struct UnkGrabLimits_l13d4f4 {
    f32 min[3];        // 0x0
    f32 max[3];        // 0xc
    f32 other_drop;    // 0x18
    f32 owner_drop;    // 0x1c
    u32 other_ground;  // 0x20
    u32 owner_ground;  // 0x24
};

static inline u64 GrabBoneKey() {
    return GameManagerIdTable().field_0xd38.data->Key();
}

// The boss character class of the actor's AI, or null when its AI is not a boss's.
static inline UnkBossCharClass_l13d4f4* BossCharClass(UnkGrabActor_l13d4f4* actor) {
    ReflectedObject* ai = actor->ai;
    if (!ai || !fn_710009d50c(ai->refl_GetDynamicClass(), fn_71003ab524()))
        return nullptr;
    ReflectedObject* char_class = static_cast<UnkBossAI_l13d4f4*>(ai)->char_class;
    if (!char_class || !fn_710009d50c(char_class->refl_GetDynamicClass(), fn_71004186ec()))
        return nullptr;
    return static_cast<UnkBossCharClass_l13d4f4*>(char_class);
}

static inline bool InRange(f32 value, f32 min, f32 max) {
    return value >= min && value <= max;
}

// Whether the ground under the actor is no deeper than `max_drop` (a negative one accepts any).
inline bool DropAccepts(const f32& max_drop, UnkGrabActor_l13d4f4* const& actor) {
    if (!(max_drop >= 0.0f) || !actor->movement)
        return true;
    base::math::Vector3 pos(actor->transform.m[3], actor->transform.m[7], actor->transform.m[11]);
    return fn_71010d0e88(reinterpret_cast<UnkProbeMovement_ovb0048*>(actor->movement), &pos, 1000.0f) <= max_drop;
}

// Whether the ground flags accept the actor: bit 1 wants it on the ground, bit 2 off it.
static inline bool GroundAccepts(const u32& flags, UnkGrabActor_l13d4f4* actor) {
    if ((flags & 2) && actor->movement && !actor->movement->on_ground)
        return false;
    if ((flags & 4) && actor->movement && actor->movement->on_ground)
        return false;
    return true;
}

bool fn_710113d4f4(UnkGrabComponent_ovb0057* component, UnkGrabRequest_ovb0057* request, void* limits,
                   UnkGrabActor_ovb0057* other_actor) {
    UnkGrabComponent_l13d4f4* self = reinterpret_cast<UnkGrabComponent_l13d4f4*>(component);
    UnkGrabRequest_l13d4f4* req = reinterpret_cast<UnkGrabRequest_l13d4f4*>(request);
    UnkGrabLimits_l13d4f4* lim = static_cast<UnkGrabLimits_l13d4f4*>(limits);
    UnkGrabActor_l13d4f4* other = reinterpret_cast<UnkGrabActor_l13d4f4*>(other_actor);

    if (req->mode == 1)
        return false;

    f32 facing = fn_710002614c(&other->transform).m[2] * fn_710002614c(&self->owner->transform).m[2];
    if (UnkBossCharClass_l13d4f4* boss = BossCharClass(self->owner)) {
        if (!(facing < 0.0f) && boss->field_0x520)
            return false;
    } else if (!(facing < 0.0f)) {
        return false;
    }

    const CStrId* action = req->linked_action.data == &g_string_pool->empty ? &req->action : &req->linked_action;
    if (action->data != &g_string_pool->empty) {
        if (UnkAnimActionSetsOwner* anim = self->owner->anim) {
            UnkMtx44_b46a2 bone = {};
            bone.m[15] = 1.0f;
            bone.m[10] = 1.0f;
            bone.m[5] = 1.0f;
            bone.m[0] = 1.0f;
            fn_7101179de0(anim, reinterpret_cast<void*>(action->data->Key()), GrabBoneKey(), 0.0f, &bone, 0);
            if (!InRange(other->transform.m[3] - bone.m[3], lim->min[0], lim->max[0]))
                return false;
            if (!InRange(other->transform.m[7] - bone.m[7], lim->min[1], lim->max[1]))
                return false;
            if (!InRange(other->transform.m[11] - bone.m[11], lim->min[2], lim->max[2]))
                return false;
        }
    }

    if (!GroundAccepts(lim->other_ground, other))
        return false;
    if (!GroundAccepts(lim->owner_ground, self->owner))
        return false;

    if (!DropAccepts(lim->other_drop, other))
        return false;
    return DropAccepts(lim->owner_drop, self->owner);
}
