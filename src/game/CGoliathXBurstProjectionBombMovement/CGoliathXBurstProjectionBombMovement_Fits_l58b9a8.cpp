// CGoliathXBurstProjectionBombMovement's unit: whether a point (offset by the movement's own offset) lies in
// the movement's bounds and a 50-unit circle there touches neither of the owner's two named colliders.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "game/CCollisionComponent.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkTU2510.h"
#include "types.h"

// The names of the owner's two colliders.
__attribute__((visibility("hidden"))) extern const base::global::CStrId g_unk_71726e5d20[2];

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

// The circle shape, built around a point.
struct UnkBombCircle_l58b9a8 : UnkLavaDropsShape_A2_b71 {
    UnkBombCircle_l58b9a8(const base::math::CVector3D& center, f32 radius)
        : UnkLavaDropsShape_A2_b71(&center, radius) {}
};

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
    UnkPlayerMovementSource* collision = self->owner->actor->collision;
    u32 clear = 1;
    if (collision) {
        for (const base::global::CStrId& name : g_unk_71726e5d20) {
            if (void* collider = fn_710086406c(collision, &name)) {
                UnkBombCircle_l58b9a8 shape(base::math::CVector3D{point.x, point.y, 0.0f}, 50.0f);
                if (fn_7100d57ca0(&shape, shape.body, collider, nullptr, 0)) {
                    clear = 0;
                    break;
                }
            }
        }
    }
    return clear;
}
