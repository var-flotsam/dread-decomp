// CChozoCommanderKiStrikeAttack's unit: places the grab bone (string id 0x1a7) on track 0xf4061ff25a2163d6
// of the owner's character class (fn_7101179e68) and returns how far, in height, the placed point is from
// the commander's height (+0x15d1c/+0x15d24) on the side the owner faces. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU1134.h"
#include "types.h"

struct UnkAnimationComponent;

bool fn_7101179e68(void* anim, UnkCutsceneTimeline* timeline, u64 key, base::math::Matrix44* out, u32 b);

struct UnkKiStrikeCommander_l4367c0 {
    u8 pad_0x0[0x15d1c];
    f32 field_0x15d1c[3];
};

struct UnkKiStrike_l4367c0 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
};

static inline u64 GrabBoneKey() {
    return base::reflection::refl_GetStrIdTable<0x7100031894>().ids[0x1a7].data->Key();
}

f32 fn_71004367c0(UnkKiStrike_l4367c0* self) {
    auto* component = static_cast<base::reflection::ReflectedObject*>(self->owner->field_0x240);
    auto* commander = reinterpret_cast<UnkKiStrikeCommander_l4367c0*>(
        component && fn_710009d50c(component->refl_GetDynamicClass(), fn_710044e708()) ? component : nullptr);
    base::math::Matrix44 point = {};
    point.m[15] = 1.0f;
    point.m[10] = 1.0f;
    point.m[5] = 1.0f;
    point.m[0] = 1.0f;
    const u64 kGrabTrack = 0xf4061ff25a2163d6;
    void* anim = self->owner->field_0x220;
    UnkCutsceneTimeline* timeline =
        static_cast<UnkCutsceneTimeline*>(fn_7101177d2c(static_cast<UnkAnimationComponent*>(anim), kGrabTrack));
    u64 bone = GrabBoneKey();
    fn_710117808c(static_cast<UnkAnimationComponent*>(anim), kGrabTrack);
    if (!fn_7101179e68(anim, timeline, bone, &point, 2))
        return 0.0f;
    f32* heights = commander->field_0x15d1c;
    UnkActor* target = fn_7100d7c990(self->owner);
    const base::math::Matrix44& world = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(target->field_0x38));
    base::math::CopyMatrix(&point, fn_71000127c8(world, point));
    const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
    f32* height = m.m[2] > 0.0f ? &heights[2] : heights;
    return __builtin_fabsf(*height - point.m[3]);
}
