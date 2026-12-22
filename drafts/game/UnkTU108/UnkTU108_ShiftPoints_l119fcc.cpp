// Unit 108: moves every point of a polygon by an offset, passing each through a mapping function when
// a filter is given, then marks the polygon dirty. Names and layouts are placeholders.
#include <functional>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkTU55.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector2D;

struct UnkPolygon2D_A1b71;

struct UnkPoint_l119fcc {
    f32 x, y, z;
};

struct UnkPoints_l119fcc {
    UnkPoint_l119fcc* data;
    u32 count;  // 0x8
    u8 pad_0xc[0x1c];
    f32 field_0x28;
    u8 pad_0x2c;
    bool dirty;  // 0x2d
};

// The mapping step built from the filter; its call is a function of its own.
struct UnkFilterMap_l119fcc {
    const std::function<bool(const CVector2D&)>& filter;
    base::math::Vector3 operator()(const base::math::Vector3& v) const;
};

using UnkMap_l119fcc = std::function<base::math::Vector3(const base::math::Vector3&)>;

inline void ShiftPoints(UnkPoints_l119fcc* self, const UnkVec2Result& offset,
                        const UnkMap_l119fcc& map) {
    for (UnkPoint_l119fcc* p = self->data; p < self->data + self->count; ++p) {
        base::math::Vector3 v(p->x + offset.x, p->y + offset.y, 0.0f);
        if (map)
            v = map(v);
        fn_710007b444(p, reinterpret_cast<const UnkVec3*>(&v));
    }
    self->field_0x28 = self->field_0x28 + 0.0f;
    self->dirty = true;
}

void fn_7100119fcc(UnkPolygon2D_A1b71* polygon, const CVector2D* point,
                   const std::function<bool(const CVector2D&)>& filter) {
    UnkPoints_l119fcc* self = reinterpret_cast<UnkPoints_l119fcc*>(polygon);
    const UnkVec2Result offset(reinterpret_cast<const UnkVec2Result&>(*point));
    if (filter)
        ShiftPoints(self, offset, UnkFilterMap_l119fcc{filter});
    else
        ShiftPoints(self, offset, UnkMap_l119fcc());
}
