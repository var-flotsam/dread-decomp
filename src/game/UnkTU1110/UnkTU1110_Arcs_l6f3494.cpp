// UnkTU1110: rebuilds two cached half-circle outlines around a position when the frame stamp or the
// position (beyond 0.1) changed, then copies both cached outlines out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/UnkGameManager.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "types.h"

using base::math::Vector3;

void fn_7100c66c60(f32 startAngle, f32 step, f32 radius, f32 offset, const Vector3* center,
                   const Vector3* axisA, const Vector3* axisB, u32 flags, UnkTileOutlines* out, u32 count);

struct UnkArcCache {
    u8 pad_0x0[0x8];
    u8 field_0x8[0x120];    // the right half-circle's outlines
    u8 field_0x128[0x120];  // the left half-circle's outlines
    u32 field_0x248;        // the stamp the outlines were built at
    Vector3 field_0x24c;    // the position they were built around
    f32 field_0x258;        // radius
    u32 field_0x25c;        // segments per half-circle
};
static_assert(__builtin_offsetof(UnkArcCache, field_0x248) == 0x248, "UnkArcCache layout");
static_assert(__builtin_offsetof(UnkArcCache, field_0x25c) == 0x25c, "UnkArcCache layout");

// The manager's frame stamp.
static inline u32 CurrentStamp() {
    return g_unk_7101d47310->field_0x2284;
}

static inline bool IsNear(f32 v, f32 cached) {
    f32 lo = v + -0.1f;
    f32 hi = v + 0.1f;
    return lo <= cached && cached <= hi;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_71006f3494(UnkArcCache* self, const Vector3* pos, UnkTileOutlines* outA, UnkTileOutlines* outB) {
    fn_7100d633ec(outA);
    fn_7100d633ec(outB);

    u32 stamp = CurrentStamp();
    if (self->field_0x248 != stamp ||!IsNear(pos->x, self->field_0x24c.x) ||
        !IsNear(pos->y, self->field_0x24c.y) || !IsNear(pos->z, self->field_0x24c.z)) {
        fn_7100d633ec(reinterpret_cast<UnkTileOutlines*>(self->field_0x8));
        fn_7100d633ec(reinterpret_cast<UnkTileOutlines*>(self->field_0x128));

        f32 step = 3.1415927f / (f32)self->field_0x25c;

        Vector3 center1 = *pos;
        Vector3 axisA1(1.0f, 0.0f, 0.0f);
        Vector3 axisB1(-0.0f, -1.0f, -0.0f);
        fn_7100c66c60(-1.5707964f, step, self->field_0x258, 0.0f, &center1, &axisA1, &axisB1, 0x80409,
                      reinterpret_cast<UnkTileOutlines*>(self->field_0x128), 20);

        Vector3 center2 = *pos;
        Vector3 axisA2(-1.0f, -0.0f, -0.0f);
        Vector3 axisB2(0.0f, 1.0f, 0.0f);
        fn_7100c66c60(1.5707964f, step, self->field_0x258, 0.0f, &center2, &axisA2, &axisB2, 0x80409,
                      reinterpret_cast<UnkTileOutlines*>(self->field_0x8), 20);

        self->field_0x248 = CurrentStamp();
        self->field_0x24c = *pos;
    }

    fn_7100d62ca8(outA, self->field_0x8);
    fn_7100d62ca8(outB, self->field_0x128);
    return true;
}
