// CDemolitionBlockSonarTargetComponent's unit: whether a point is within `tolerance` of the nearer side of the
// block's bounds on both axes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "game/CActorComponent.h"
#include "game/CCollisionComponent.h"
#include "types.h"

// A 2D box, returned through memory (its copy constructor is not trivial).
struct UnkSonarBounds_la0fbd8 {
    f32 min_x, min_y;
    f32 max_x, max_y;

    UnkSonarBounds_la0fbd8(const UnkSonarBounds_la0fbd8& o)
        : min_x(o.min_x), min_y(o.min_y), max_x(o.max_x), max_y(o.max_y) {}
};

struct UnkSonarPoint_la0fbd8 {
    f32 x, y;
};

struct UnkSonarPart_la0fbd8;

bool fn_71008c5898(UnkSonarPart_la0fbd8* part);

struct UnkSonarActor_la0fbd8 {
    u8 pad_0x0[0x2a0];
    void* field_0x2a0;
};

struct UnkSonarPart_la0fbd8 {
    u8 pad_0x0[0x30];
    UnkSonarActor_la0fbd8* actor;  // 0x30
};

struct UnkSonarHolder_la0fbd8 {
    u8 pad_0x0[0x10];
    UnkSonarPart_la0fbd8* part;  // 0x10
};

struct UnkSonarTarget_la0fbd8 {
    u8 pad_0x0[0x40];
    UnkSonarHolder_la0fbd8* holder;  // 0x40
};

// The end of [lo, hi] that is nearer to `v`.
inline f32 NearerEnd_la0fbd8(const f32& v, const f32& lo, const f32& hi) {
    f32 center = (lo + hi) * 0.5f;
    f32 half = (hi - lo) * 0.5f;
    return center + (v > center ? half : -half);
}

bool fn_7100a0fbd8(UnkSonarTarget_la0fbd8* self, const UnkSonarPoint_la0fbd8* point, f32 tolerance) {
    if (!fn_710024fbc8(self) || !self->holder)
        return false;
    UnkSonarPart_la0fbd8* part = self->holder->part;
    if (!part || !fn_71008c5898(part))
        return false;
    UnkSonarBounds_la0fbd8 bounds = fn_71008653c0(self->holder->part->actor->field_0x2a0, 0x7fffffff, 0);
    f32 edge_x = NearerEnd_la0fbd8(point->x, bounds.min_x, bounds.max_x);
    auto y = point->y;
    f32 edge_y = NearerEnd_la0fbd8(point->y, bounds.min_y, bounds.max_y);
    auto tmp1 = fabsf(y - edge_y);
    return 0 == (fabsf(point->x - edge_x) > tolerance) & ((tmp1 > tolerance) == 0);
}
