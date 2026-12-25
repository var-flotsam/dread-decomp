// CCharClassTakumakuAIComponent: picks the actor's animation mode from its frozen, attack, animation-track
// (crazy and push tracks) and Takumaku AI components, and the other actor's melee component.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAttackComponent.h"
#include "game/CCharClassAIComponent.h"
#include "game/CFrozenComponent.h"
#include "game/CMeleeComponent.h"
#include "game/CTakumakuAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkSluggerPos.h"
#include "game/UnkTU2702.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkTakumaku_71006d6144;
bool fn_71006d6144(UnkTakumaku_71006d6144* self);  // the AI's crazy attack may be left

struct UnkTakumakuCharClass_l6d3558 {
    u8 pad_0x0[0x15c];
    u32 field_0x15c;  // the mode while frozen
};

static inline bool AllowsCrazy(UnkAnimationComponent* tracks) {
    return tracks && fn_710117b348(tracks, fn_7100ce9338());
}

// How far the other actor is ahead of the AI's position, along the actor's facing.
static inline f32 DistanceAhead(void* ai, UnkActor* actor, UnkActor* other) {
    if (!ai)
        return 0.0f;
    UnkSluggerPos pos = fn_71011008a8(ai, 0);
    f32 x = other->field_0x44;
    f32 y = other->field_0x54;
    f32 z = other->field_0x64;
    f32 dx = x - pos.x;
    f32 dy = y - pos.y;
    f32 dz = z - pos.z;
    const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
    f32 fx = m.m[2];
    f32 fy = m.m[6];
    f32 fz = m.m[10];
    return dx * fx + dy * fy + dz * fz;
}

u32 fn_71006d3558(UnkTakumakuCharClass_l6d3558* self, UnkActor* actor, UnkActor* other) {
    fn_7100414160();
    void* attack = actor->field_0x258;
    UnkAnimationComponent* tracks = static_cast<UnkAnimationComponent*>(actor->field_0x220);
    void* frozen = actor->field_0x2c8;
    ReflectedObject* component = static_cast<ReflectedObject*>(actor->field_0x240);
    UnkTakumaku_71006d6144* ai = nullptr;
    if (component && fn_710009d50c(component->refl_GetDynamicClass(), fn_71006d3ba8()))
        ai = reinterpret_cast<UnkTakumaku_71006d6144*>(component);
    void* melee = other ? other->field_0x2f8 : nullptr;
    if (frozen && fn_71007f9f20(frozen))
        return self->field_0x15c;

    bool crazy = attack && fn_7101136308(attack) && AllowsCrazy(tracks);
    bool ready = ai != nullptr;
    if (crazy) {
        f32 ahead = DistanceAhead(ai, actor, other);
        ready = ai && !(ahead < -0.001f) ? fn_71006d6144(ai) : ahead < -0.001f;
        if (!ready)
            return 2;
    }

    if (tracks && fn_710117b348(tracks, fn_7100bfca98()))
        return 1;
    if (!ready || !fn_71006d44a0(ai))
        return 1;
    if (melee && fn_710092b6f8(melee))
        return 5;
    return 4;
}
