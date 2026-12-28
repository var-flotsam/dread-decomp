// Unit 2702 (hint CAIComponent): returns one of two ids of the id table for the side a direction points
// to: by the sign of its x, or, in mode 2 when the owner's check (fn_71010cc3a4) says 1, by its cross
// product with the owner's up axis.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/CEnemyMovement.h"
#include "game/UnkGameManagerIdTable.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;

struct UnkSideOwner_l109858 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x218 - 0x78];
    void* field_0x218;
};
static_assert(__builtin_offsetof(UnkSideOwner_l109858, field_0x218) == 0x218, "layout");

struct UnkSideData_l109858 {
    u8 pad_0x0[0xec];
    u32 mode;  // 0xec
};

struct UnkSideAI_l109858 {
    u8 pad_0x0[0x30];
    UnkSideOwner_l109858* owner;  // 0x30
    u8 pad_0x38[0x1610 - 0x38];
    UnkSideData_l109858* data;  // 0x1610
};
static_assert(__builtin_offsetof(UnkSideAI_l109858, data) == 0x1610, "layout");

static inline const CStrId& RightSideId_l109858() {
    return GameManagerIdTable().field_0x15f0;
}
static inline const CStrId& LeftSideId_l109858() {
    return GameManagerIdTable().field_0x1df0;
}

struct UnkReactAI_l108c9c;
CStrId fn_7101109858(UnkReactAI_l108c9c* component, const CVector2D* direction) {
    const UnkSideAI_l109858* self = reinterpret_cast<const UnkSideAI_l109858*>(component);
    CStrId side;
    if (self->data->mode == 2 && fn_71010cc3a4(self->owner->field_0x218) == 1) {
        const base::math::Matrix44& transform = fn_710002614c(&self->owner->transform);
        f32 up_x = transform.m[1];
        f32 up_y = transform.m[5];
        f32 across = up_y * direction->x;
        f32 along = up_x * direction->y;
        f32 cross = along - across;
        if (!(cross >= 0.0f)) {
            side = RightSideId_l109858();
            return side;
        }
        side = LeftSideId_l109858();
        return side;
    }
    side = direction->x <= 0.0f ? LeftSideId_l109858() : RightSideId_l109858();
    return side;
}
