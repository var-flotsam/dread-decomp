// CBatalloonAIComponent's unit (tools/tu_map.py unit 583): while animation kind 11 plays, fades a value to 0
// when the Batalloon's shape overlaps the collision tree (else to 1), and writes it to the animation's bag.
// Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "game/CAnimationComponent.h"
#include "game/PropertyBag.h"
#include "game/UnkGameManager.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkTU2510.h"
#include "game/logic/collision/CCircleShape2D.h"
#include "types.h"

__attribute__((visibility("hidden"))) extern base::global::CStrId g_unk_71726c0110;

struct UnkBatalloonAnim_l3de48c {
    u8 pad_0x0[0x80];
    PropertyBag bag;  // +0x80
};

struct UnkBatalloonCollider_l3de48c {
    u8 pad_0x0[0x3cc];
    u32 mask;  // +0x3cc
};

struct UnkPoint_l3de48c {
    f32 x, y, z;
};

struct UnkBatalloonOwner_l3de48c {
    u8 pad_0x0[0x44];
    f32 x;  // +0x44
    u8 pad_0x48[0xc];
    f32 y;  // +0x54
    u8 pad_0x58[0xc];
    f32 z;  // +0x64
    u8 pad_0x68[0x190];
    UnkBatalloonCollider_l3de48c* collider;  // +0x1f8
    u8 pad_0x200[0x20];
    UnkTakumakuComponent* animation;  // +0x220

    UnkPoint_l3de48c Position() const { return {x, y, z}; }
};
static_assert(__builtin_offsetof(UnkBatalloonOwner_l3de48c, animation) == 0x220, "");

struct UnkFadeParams_l3de48c {
    u8 pad_0x0[0x538];
    f32 radius;  // +0x538
    f32 speed;   // +0x53c
};

struct UnkFade_l3de48c {
    UnkFadeParams_l3de48c* params;
    u8 pad_0x8[0xc];
    f32 current;   // +0x14
    f32 from;      // +0x18
    f32 to;        // +0x1c
    f32 duration;  // +0x20
    f32 elapsed;   // +0x24

    void SetTarget(f32 target) {
        const f32 start = current;
        from = start;
        to = target;
        duration = __builtin_fabsf(target - start) / params->speed;
        elapsed = 0.0f;
    }
    void Update(f32 dt) {
        elapsed += dt;
        f32 value = to;
        if (elapsed < duration) {
            f32 t = elapsed / duration;
            t = !(t >= 1.0f) ? t : 1.0f;
            value = from + t * (to - from);
        }
        from = to = value;
        current = value;
    }
};

struct UnkBatalloonAI_l3de48c {
    u8 pad_0x0[0x30];
    UnkBatalloonOwner_l3de48c* owner;  // +0x30
    u8 pad_0x38[0x14698];
    UnkFade_l3de48c fade;  // +0x146d0
};
static_assert(__builtin_offsetof(UnkBatalloonAI_l3de48c, fade) == 0x146d0, "");

// Whether a circle of `radius` at `pos` overlaps anything in `tree` that `mask` selects.
inline bool OverlapsTree_l3de48c(UnkTree* tree, u32 mask, const UnkPoint_l3de48c& pos, f32 radius) {
    UnkLavaDropsShape_A2_b71 shape(&pos, radius);
    return QueryCollisionTreeForTransformedShapeOverlaps(tree, mask, reinterpret_cast<UnkShape*>(&shape),
                                                         reinterpret_cast<const UnkMtx44*>(&g_unk_7101a1a680),
                                                         nullptr, 0);
}

inline f32 Target_l3de48c(UnkBatalloonAI_l3de48c* self) {
    UnkTakumakuComponent* animation = self->owner->animation;
    if (animation && fn_7101178e6c(animation, 11)) {
        UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
        UnkTree* tree = sub ? static_cast<UnkTree*>(sub->field_0x820) : nullptr;
        const auto* params = self->fade.params;
        if (params) {
        UnkPoint_l3de48c position;
        if (tree && params->radius > 0.0f) {
            UnkBatalloonOwner_l3de48c* owner = self->owner;
            u32 mask = owner->collider->mask;
            position = owner->Position();
            if (OverlapsTree_l3de48c(tree, mask, position, params->radius))
                return 0.0f;
        }
        }
    }
    return 1.0f;
}

void fn_71003de48c(UnkBatalloonAI_l3de48c* self, f32 dt) {
    UnkFade_l3de48c& fade = self->fade;
    fade.SetTarget(Target_l3de48c(self));
    fade.Update(dt);
    UnkBatalloonAnim_l3de48c* anim = reinterpret_cast<UnkBatalloonAnim_l3de48c*>(self->owner->animation);
    if (anim)
        fn_710033187c(&anim->bag, g_unk_71726c0110, fade.current);
}
