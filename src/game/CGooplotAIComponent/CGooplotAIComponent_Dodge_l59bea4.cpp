// CGooplotAIComponent unit: on a request with flag 0x4 of +0xb6, when the owner moves and is turned
// sideways enough, sends it off along its side axis, away from its target (fn_710059b0c0).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/CGooplotAIComponent.h"
#include "game/UnkActor.h"
#include "types.h"

using base::math::CVector3D;

struct UnkGooplotAI_l59b0c0;

struct UnkGooplotAI_l59bea4 {
    u8 pad_0x0[0x30];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0x14872 - 0x38];
    bool field_0x14872;
};
static_assert(__builtin_offsetof(UnkGooplotAI_l59bea4, field_0x14872) == 0x14872, "layout");

struct UnkGooplotRequest_l59bea4 {
    u8 pad_0x0[0xb6];
    u8 flags;  // 0xb6
};

struct UnkGooplotAIMsg_b63a3;
struct UnkGooplotRequest_b63a3;

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710059bea4(UnkGooplotAIMsg_b63a3* msgSelf, UnkGooplotRequest_b63a3* msgRequest) {
    UnkGooplotAI_l59bea4* self = reinterpret_cast<UnkGooplotAI_l59bea4*>(msgSelf);
    UnkGooplotRequest_l59bea4* request = reinterpret_cast<UnkGooplotRequest_l59bea4*>(msgRequest);
    UnkActor* owner = self->actor;
    if (!owner || !owner->field_0x218)
        return;
    if (!(request->flags & 4))
        return;

    self->field_0x14872 = false;
    f32 ox = owner->field_0x44, oy = owner->field_0x54, oz = owner->field_0x64;
    f32 targetX = fn_7100d7c990(owner)->field_0x44;
    f32 actorY = self->actor->field_0x54;
    f32 dx = ox - targetX;
    f32 dy = oy - actorY;
    f32 dist = __builtin_sqrtf(oz * oz + (dx * dx + dy * dy));

    const base::math::Matrix44& m =
        fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->actor->field_0x38));
    f32 sx = m.m[1], sy = m.m[5], sz = m.m[9];
    f32 inv = 1.0f / (__builtin_sqrtf(sx * sx + sy * sy + sz * sz) + 0.0001f);
    sx *= inv;
    sy *= inv;
    sz *= inv;
    bool level = sy + -0.3f <= 0.0f && sy + 0.3f >= 0.0f;
    if (level || sy < 0.0f)
        return;

    f32 side = dx * (1.0f / (dist + 0.0001f));
    f32 addY = side < 0.0f ? sx : -sx;
    f32 addX = side < 0.0f ? -sy : sy;
    CVector3D dir;
    dir.x = sx + addX;
    dir.y = sy + addY;
    dir.z = sz + 0.0f;
    fn_710059b0c0(reinterpret_cast<UnkGooplotAI_l59b0c0*>(self), &dir, false, true);
}
