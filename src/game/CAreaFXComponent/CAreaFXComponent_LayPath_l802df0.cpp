// CAreaFXComponent unit (tools/tu_map.py unit 1263): lays effect points along a path: for each segment, its
// start and then a point every spacing along it, each with the segment's angle (into a second list).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/FixedVector.h"
#include "base/math/CVector.h"
#include "types.h"

using base::math::CVector2D;

// A position or a rotation of the lists, zero until it is set.
struct UnkPathVec_l802df0 {
    f32 x;
    f32 y;
    f32 z;

    UnkPathVec_l802df0() : x(0.0f), y(0.0f), z(0.0f) {}
    UnkPathVec_l802df0(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

using UnkPathList_l802df0 = base::FixedVector<UnkPathVec_l802df0, 400>;

struct UnkPathPoint_l802df0 {
    CVector2D xy;
    f32 z;
};

struct UnkPathPoints_l802df0 {
    UnkPathPoint_l802df0* data;
};

struct UnkPathConfig_l802df0 {
    u8 pad_0x0[0x80];
    f32 spacing;  // 0x80
};

struct UnkPathSelf_l802df0 {
    u8 pad_0x0[0x10];
    UnkPathConfig_l802df0* config;  // 0x10
};

static inline f32 DistanceSq_l802df0(const CVector2D& a, const CVector2D& b) {
    f32 x = a.x - b.x;
    f32 y = a.y - b.y;
    return x * x + y * y;
}

static inline void AddPoint_l802df0(UnkPathList_l802df0* positions, UnkPathList_l802df0* rotations, const CVector2D& pos,
                                    f32 z, f32 angle) {
    if (positions->count >= 400)
        return;
    positions->At(positions->count) = UnkPathVec_l802df0(pos.x, pos.y, z);
    rotations->At(rotations->count) = UnkPathVec_l802df0(0.0f, 0.0f, angle);
}

void fn_7100802df0(UnkPathSelf_l802df0* self, UnkPathPoints_l802df0* points, UnkPathList_l802df0* positions,
                   UnkPathList_l802df0* rotations, u32 count, f32 z, f32 scale) {
    if (count < 2)
        return;
    f32 spacing = self->config->spacing * scale;
    f32 spacing_sq = spacing * spacing;
    for (u32 i = 1; i < count; ++i) {
        CVector2D pos = points->data[i - 1].xy;
        CVector2D end = points->data[i].xy;
        f32 dx = end.x - pos.x;
        f32 dy = end.y - pos.y;
        f32 length = sqrtf(dx * dx + dy * dy);
        if (length != 0.0f) {
            dx /= length;
            dy /= length;
        }
        f32 angle = atan2f(dx, 0.0f - dy) - 1.5707964f;
        AddPoint_l802df0(positions, rotations, pos, z, angle);
        while (DistanceSq_l802df0(pos, end) > spacing_sq) {
            pos.x = spacing * dx + pos.x;
            pos.y = spacing * dy + pos.y;
            AddPoint_l802df0(positions, rotations, pos, z, angle);
        }
    }
}
