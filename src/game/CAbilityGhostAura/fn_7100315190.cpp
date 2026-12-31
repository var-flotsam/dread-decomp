// CAbilityGhostAura unit: orders two targets by their planar distance to the context's point (-1, 0 or 1);
// on a tie, when the context has a direction and both targets are flagged (bit 4 at 0x2c), by who faces it
// more.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkBlock_7100314fb4.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkGhostAuraSortCtx_l315190;

struct UnkGhostAuraTargetA_l315190 {
    u8 pad_0x0[4];
    CVector2D position;
    u8 pad_0xc[0x1c - 0xc];
    CVector3D normal;
    u8 pad_0x28[4];
    u8 flags;
};

inline f32 PlanarDistanceSq_l315190(const UnkBlock_7100314fb4& point, const CVector2D position) {
    const CVector2D offset = {point.x - position.x, point.y - position.y};
    return offset.x * offset.x + offset.y * offset.y;
}

inline f32 Dot_l315190(const CVector3D& a, const CVector3D& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

s32 fn_7100315190(const UnkGhostAuraSortCtx_l315190* ctx_, const UnkGhostAuraTargetA_l315190* a,
                  const UnkGhostAuraTargetA_l315190* b) {
    auto* ctx = reinterpret_cast<const UnkBlock_7100314fb4*>(ctx_);
    const f32 planar_b = PlanarDistanceSq_l315190(*ctx, b->position);
    const f32 z = ctx->z;
    const f32 planar_a = PlanarDistanceSq_l315190(*ctx, a->position);
    const f32 diff = (z * z + planar_b) - (z * z + planar_a);
    f32 order = (diff > 0.0f) - (diff < 0.0f);
    s32 result = static_cast<s32>(order);
    const CVector3D* direction = ctx->field_0x10;
    if (direction == nullptr || result != 0)
        return result;
    if (!(b->flags & 0x10))
        return 0;
    if (!(a->flags & 0x10))
        return 0;
    const f32 facing_b = Dot_l315190(b->normal, *direction);
    const f32 facing_a = Dot_l315190(a->normal, *direction);
    return facing_a > facing_b;
}
