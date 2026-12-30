// Unit 107: whether a point lies inside a capsule standing on the y axis (its straight part, or either end
// circle).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "engine/UnkCapsule2D.h"
#include "game/UnkTU107.h"
#include "types.h"

using base::math::CVector2D;

struct UnkCircle2D {
    UnkVec2Result center;
    f32 radius;
    UnkCircle2D(const UnkVec2Result& c, f32 r) : center(c), radius(r) {}
};

static inline UnkVec2Result Add(const UnkVec2Result& a, const UnkVec2Result& b) {
    return UnkVec2Result(a.x + b.x, a.y + b.y);
}

static inline UnkVec2Result Subtract(const UnkVec2Result& a, const UnkVec2Result& b) {
    return UnkVec2Result(a.x - b.x, a.y - b.y);
}

static inline bool Contains(const UnkCircle2D& circle, const CVector2D* point) {
    // The test reads only the centre a capsule starts with.
    return fn_710010f838(&circle, reinterpret_cast<const UnkCapsule2D*>(point), 0.0f);
}

static inline bool InBox(const CVector2D* point, const UnkVec2Result& min, const UnkVec2Result& max) {
    return point->x >= min.x && point->x <= max.x && point->y >= min.y && point->y <= max.y;
}

bool fn_710010f774(const UnkCapsule2D* capsule, const CVector2D* point) {
    const UnkVec2Result extent(capsule->radius, capsule->half_height);
    return InBox(point, Subtract(capsule->center, extent), Add(capsule->center, extent)) ||
           Contains(UnkCircle2D(Subtract(capsule->center, UnkVec2Result(0.0f, capsule->half_height)), capsule->radius),
                    point) ||
           Contains(UnkCircle2D(Add(capsule->center, UnkVec2Result(0.0f, capsule->half_height)), capsule->radius),
                    point);
}
