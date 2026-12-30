// behaviortree::CHyperDashAttackAction's unit (tools/tu_map.py unit 662): clamps the dash target to the AI's path
// ends, then retargets or launches the dash by the sides the target, the enemy and the owner's facing are on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkKraidCreatureVec.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2702.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkHyperDashAction_l44a790;
bool fn_710044a790(UnkHyperDashAction_l44a790* self);

// The dash's owner: the members of UnkActor (game/UnkActor.h) read here, with its transform typed.
struct UnkDashOwner_l449944 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x220 - 0x94];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x18];
    ReflectedObject* ai;  // 0x240
};
static_assert(__builtin_offsetof(UnkDashOwner_l449944, ai) == 0x240, "layout");

struct UnkHyperDashAttackAction_l4496a8;
struct UnkHyperDashAttack_l449944 {
    u8 pad_0x0[0x18];
    UnkDashOwner_l449944* owner;  // 0x18
    u8 pad_0x20[0x74 - 0x20];
    f32 target_x;  // 0x74
};

struct UnkHyperDashAim_l44aae8;
bool fn_710044aae8(UnkHyperDashAim_l44aae8* self);

struct UnkDashTarget_l449944 {
    void** vtable;

    bool vf_0xe8(f32* out) {
        return reinterpret_cast<bool (*)(UnkDashTarget_l449944*, f32*)>(vtable[0xe8 / 8])(this, out);
    }
};

struct UnkCommanderAI_l449944 {
    u8 pad_0x0[0x10];
    ReflectedObject* tunable;  // 0x10
};

struct UnkCommanderTunable_l449944 {
    u8 pad_0x0[0x15b8];
    f32 field_0x15b8;
};

struct UnkTargetPath_l449944 {
    u8 pad_0x0[0xf9];
    bool field_0xf9;
};

// The object when it is there and of the class, or null.
template <const base::reflection::CClass* (*Getter)()>
static inline ReflectedObject* Cast(ReflectedObject* object) {
    return object && fn_710009d50c(object->refl_GetDynamicClass(), Getter()) ? object : nullptr;
}

static inline f32 Sign(f32 x) {
    return static_cast<f32>((x > 0.0f) - (x < 0.0f));
}

static inline f32 Facing(UnkDashOwner_l449944* owner) {
    return owner->xform.GetMatrix().m[2];
}

// NON_MATCHING(minor): which registers hold some of the values; every instruction is the same
bool fn_7100449944(UnkHyperDashAttackAction_l4496a8* action, void* target) {
    UnkHyperDashAttack_l449944* self = reinterpret_cast<UnkHyperDashAttack_l449944*>(action);
    base::math::Vector3 position = self->owner->xform.GetTranslation();
    bool on_track = fn_710117b348(self->owner->animation, fn_7100c25518());
    if (!target || on_track)
        return false;

    ReflectedObject* ai = Cast<fn_710044e708>(self->owner->ai);
    ReflectedObject* object = ai ? reinterpret_cast<UnkCommanderAI_l449944*>(ai)->tunable : nullptr;
    auto* tunable = reinterpret_cast<UnkCommanderTunable_l449944*>(Cast<fn_710044d0c0>(object));

    UnkActor* other = fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner));
    if (!other)
        return false;
    UnkTargetPath_l449944* path = static_cast<UnkTargetPath_l449944*>(other->field_0x1f0);
    if (tunable && path) {
        // The dash's end, kept between the two ends of the AI's path.
        bool found = static_cast<UnkDashTarget_l449944*>(target)->vf_0xe8(&self->target_x);
        f32 first = position.x;
        CAIComponent_GetPathFirstLegStartX(reinterpret_cast<UnkChozoWarriorAI_b66a2*>(ai), &first);
        f32 last = position.x;
        fn_71010fc284(reinterpret_cast<UnkChozoWarriorAI_b66a2*>(ai), &last);
        self->target_x = self->target_x <= first ? first : (self->target_x >= last ? last : self->target_x);
        if (found && __builtin_fabsf(position.x - self->target_x) > tunable->field_0x15b8) {
            f32 to_target = self->target_x - position.x;
            f32 to_other = other->field_0x44 - position.x;
            f32 facing = Sign(Facing(self->owner));
            f32 side = Sign(to_target);
            if (!(side == Sign(to_other) && __builtin_fabsf(to_other) < __builtin_fabsf(to_target)))
                return fn_710044aae8(reinterpret_cast<UnkHyperDashAim_l44aae8*>(self));
            if (facing != side || path->field_0xf9)
                return false;
            const UnkKraidCreatureVec offset = fn_7100d7be08(other);
            if (__builtin_fabsf(offset.x) > 500.0f) {
                const UnkKraidCreatureVec again = fn_7100d7be08(other);
                if (Sign(again.x) == Sign(Facing(self->owner)))
                    return false;
            }
            return fn_710044a790(reinterpret_cast<UnkHyperDashAction_l44a790*>(self));
        }
    }
    return false;
}
