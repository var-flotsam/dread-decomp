// CGoliathXBurstProjectionBombMovement's unit: whether a point (offset by the movement's own offset) lies in
// the movement's bounds and a 50-unit circle there touches neither of the owner's two named colliders.
// Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "game/CCollisionComponent.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkTU2510.h"
#include "types.h"

__attribute__((visibility("hidden"))) extern const u8 g_unk_71726e5d20[];
__attribute__((visibility("hidden"))) extern const u8 g_unk_71726e5d28[];

struct UnkBombOwnerActor_l58b9a8 {
    u8 pad_0x0[0x2a0];
    UnkPlayerMovementSource* collision;  // 0x2a0
};

struct UnkBombOwner_l58b9a8 {
    u8 pad_0x0[0x10];
    UnkBombOwnerActor_l58b9a8* actor;  // 0x10
};

struct UnkBombMovement_l58b9a8 {
    u8 pad_0x0[0x230];
    UnkBombOwner_l58b9a8* owner;  // 0x230
    u8 pad_0x238[0xd7c - 0x238];
    base::math::CVector3D offset;  // 0xd7c
    u8 pad_0xd88[0xdac - 0xd88];
    base::math::CVector2D boundsMin;  // 0xdac
    base::math::CVector2D boundsMax;  // 0xdb4
};
static_assert(__builtin_offsetof(UnkBombMovement_l58b9a8, boundsMax) == 0xdb4, "movement");

static inline bool Touches_l58b9a8(const base::math::CVector2D& point, void* collider) {
    base::math::CVector3D center = {point.x, point.y, 0.0f};
    UnkLavaDropsShape_A2_b71 shape(&center, 50.0f);
    return fn_7100d57ca0(&shape, shape.body, collider, nullptr, 0);
}

// Whether a circle at point touches neither of the two named colliders.
static inline bool IsClear_l58b9a8(UnkPlayerMovementSource* collision, const base::math::CVector2D& point) {
    bool clear = true;
    if (!collision)
        return clear;
    if (void* collider = fn_710086406c(collision, g_unk_71726e5d20)) {
        bool touches = Touches_l58b9a8(point, collider);
        clear = !touches;
        if (touches)
            return clear;
    }
    if (void* collider = fn_710086406c(collision, g_unk_71726e5d28)) {
        if (Touches_l58b9a8(point, collider))
            clear = false;
    }
    return clear;
}

bool fn_710058b9a8(UnkBombMovement_l58b9a8* self, const base::math::CVector3D* position) {
    base::math::CVector2D point;
    {
        base::math::CVector3D at = self->offset + *position;
        fn_710007b430(&point, &at);
    }
    if (!(point.x >= self->boundsMin.x) || !(point.x <= self->boundsMax.x) || !(point.y >= self->boundsMin.y) ||
        !(point.y <= self->boundsMax.y))
        return false;

    if (!self->owner || !self->owner->actor)
        return true;
    return IsClear_l58b9a8(self->owner->actor->collision, point);
}
