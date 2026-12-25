// CBatalloonAIComponent's unit (tools/tu_map.py unit 583): while animation kind 11 plays, fades a value to 0
// when the Batalloon's shape overlaps the collision tree (else to 1), and writes it to the animation's bag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/CAnimationComponent.h"
#include "game/PropertyBag.h"
#include "game/UnkBatalloonAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkTU2510.h"
#include "game/logic/collision/CCircleShape2D.h"
#include "types.h"

__attribute__((visibility("hidden"))) extern base::global::CStrId g_unk_71726c0110;

// The animation component's property bag.
struct UnkBatalloonAnim_l3de48c {
    u8 pad_0x0[0x80];
    PropertyBag bag;  // +0x80
};

struct UnkBatalloonCollider_l3de48c {
    u8 pad_0x0[0x3cc];
    u32 mask;  // +0x3cc
};

struct UnkBatalloonParams_l3de48c {
    u8 pad_0x0[0x538];
    f32 radius;      // +0x538
    f32 fade_speed;  // +0x53c
};

// Whether a circle of `radius` at `pos` overlaps anything in `tree` that `mask` selects.
inline bool OverlapsTree_l3de48c(UnkTree* tree, u32 mask, const UnkBatalloonPos_l3de5f4& pos, f32 radius) {
    UnkLavaDropsShape_A2_b71 shape(&pos, radius);
    return QueryCollisionTreeForTransformedShapeOverlaps(tree, mask, reinterpret_cast<UnkShape*>(&shape),
                                                         reinterpret_cast<const UnkMtx44*>(&g_unk_7101a1a680),
                                                         nullptr, 0);
}

// Whether something the Batalloon collides with is within its fade radius.
inline bool IsTouching_l3de48c(UnkBatalloonAIComponent* self) {
    UnkGameManagerSub_0x608* scene = g_unk_7101d47310->field_0x608;
    UnkTree* tree = scene ? static_cast<UnkTree*>(scene->field_0x820) : nullptr;
    UnkBatalloonParams_l3de48c* params = self->params;
    if (!params)
        return false;
    UnkBatalloonPos_l3de5f4 position;
    if (!tree || !(params->radius > 0.0f))
        return false;
    UnkBatalloonOwner_l3de5f4* owner = self->owner;
    u32 mask = owner->collider->mask;
    position = owner->GetPos();
    return OverlapsTree_l3de48c(tree, mask, position, params->radius);
}

// Moves the fade on by `dt` and writes its value to the animation's bag.
inline void UpdateFade_l3de48c(UnkBatalloonAIComponent* self, f32 dt) {
    self->fade.Step(dt);
    if (UnkBatalloonAnim_l3de48c* anim = reinterpret_cast<UnkBatalloonAnim_l3de48c*>(self->owner->animation))
        fn_710033187c(&anim->bag, g_unk_71726c0110, self->fade.current);
}

void fn_71003de48c(UnkBatalloonAIComponent* self, f32 dt) {
    f32 target;
    UnkTakumakuComponent* animation = reinterpret_cast<UnkTakumakuComponent*>(self->owner->animation);
    if (animation && fn_7101178e6c(animation, 11) && IsTouching_l3de48c(self))
        target = 0.0f;
    else
        target = 1.0f;
    self->fade.FadeTo(target, __builtin_fabsf(target - self->fade.current) / self->params->fade_speed);
    UpdateFade_l3de48c(self, dt);
}
