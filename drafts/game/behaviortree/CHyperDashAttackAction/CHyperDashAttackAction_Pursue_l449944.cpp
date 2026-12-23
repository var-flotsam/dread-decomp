// behaviortree::CHyperDashAttackAction's unit (tools/tu_map.py unit 662): clamps the dash target to the AI's path
// ends, then retargets or launches the dash by the sides the target, the enemy and the owner's facing are on.
// Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkKraidCreatureVec.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2702.h"
#include "types.h"

using base::reflection::ReflectedObject;

// The path-end getters as their definitions have them: each hands back the raw word of the leg's x.
struct UnkAIPath_010fc31c;
bool CAIComponent_GetPathFirstLegStartX(UnkAIPath_010fc31c* self, u32* out);
bool fn_71010fc284(UnkAIPath_010fc31c* self, u32* out);

struct UnkHyperDashAction_l44a790;
bool fn_710044a790(UnkHyperDashAction_l44a790* self);

struct UnkHyperDashAttack_l449944 {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x74 - 0x20];
    f32 target_x;  // 0x74
};

bool fn_710044aae8(UnkHyperDashAttack_l449944* self);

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


template <const base::reflection::CClass* (*Getter)()>
static inline ReflectedObject* Cast(ReflectedObject* p) {
    return fn_710009d50c(p->refl_GetDynamicClass(), Getter()) ? p : nullptr;
}

static inline f32 Sign(f32 x) {
    return static_cast<f32>((x > 0.0f) - (x < 0.0f));
}

static inline f32 Facing(UnkActor* actor) {
    return fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38)).m[2];
}

bool fn_7100449944(UnkHyperDashAttack_l449944* self, void* target) {
    const u32 base_bits = reinterpret_cast<const u32&>(self->owner->field_0x44);
    bool on_track = fn_710117b348(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), fn_7100c25518());
    if (!target || on_track)
        return false;

    ReflectedObject* raw = static_cast<ReflectedObject*>(self->owner->field_0x240);
    ReflectedObject* ai = raw ? Cast<fn_710044e708>(raw) : nullptr;
    UnkCommanderTunable_l449944* tunable = nullptr;
    if (ai) {
        ReflectedObject* object = reinterpret_cast<UnkCommanderAI_l449944*>(ai)->tunable;
        if (object)
            tunable = reinterpret_cast<UnkCommanderTunable_l449944*>(Cast<fn_710044d0c0>(object));
    }

    UnkActor* other = fn_7100d7c990(self->owner);
    if (!other)
        return false;
    if (!tunable)
        return false;
    UnkTargetPath_l449944* path = static_cast<UnkTargetPath_l449944*>(other->field_0x1f0);
    if (!path)
        return false;

    bool found = static_cast<UnkDashTarget_l449944*>(target)->vf_0xe8(&self->target_x);
    u32 first_bits = base_bits;
    CAIComponent_GetPathFirstLegStartX(reinterpret_cast<UnkAIPath_010fc31c*>(ai), &first_bits);
    u32 last_bits = base_bits;
    fn_71010fc284(reinterpret_cast<UnkAIPath_010fc31c*>(ai), &last_bits);
    const f32 first = __builtin_bit_cast(f32, first_bits);
    const f32 last = __builtin_bit_cast(f32, last_bits);
    self->target_x = self->target_x <= first ? first : (self->target_x >= last ? last : self->target_x);

    if (!found || !(__builtin_fabsf(__builtin_bit_cast(f32, base_bits) - self->target_x) > tunable->field_0x15b8))
        return false;

    const f32 base = __builtin_bit_cast(f32, base_bits);
    f32 to_target = self->target_x - base;
    f32 to_other = other->field_0x44 - base;
    f32 facing = Sign(Facing(self->owner));
    f32 side = Sign(to_target);
    if (!(side == Sign(to_other) && __builtin_fabsf(to_other) < __builtin_fabsf(to_target)))
        return fn_710044aae8(self);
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
