// UnkTU2566 (the minimap's unit): recomputes the minimap's bounds from its base
// rectangle, the area's and map's rectangles, the current area's points and the markers, and
// limits them around the focus while the view is held.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/UnkMinimapRect.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;

// Something placed on the map, at (x, y).
struct UnkMinimapPoint_le94a6c {
    u8 pad_0x0[8];
    f32 x;
    f32 y;
};

// The points of an area.
struct UnkMinimapPoints_le94a6c {
    UnkMinimapPoint_le94a6c* data;
    u32 count;
    u8 pad_0xc[0x1c];

    const UnkMinimapPoint_le94a6c* begin() const { return data; }
    const UnkMinimapPoint_le94a6c* end() const { return data + count; }
};
static_assert(sizeof(UnkMinimapPoints_le94a6c) == 0x28, "UnkMinimapPoints_le94a6c layout");

// Areas' points by the area's id.
struct UnkMinimapPointMap_le94a6c {
    UnkMinimapPoints_le94a6c* values;
    CStrId* keys;
    u32 count;

    UnkMinimapPoints_le94a6c* Find(const CStrId& key) {
        for (u32 i = 0; i < count; ++i) {
            if (keys[i].data == key.data)
                return &values[i];
        }
        return &values[count];
    }
    bool Contains(const CStrId& key) { return Find(key) != &values[count]; }
    UnkMinimapPoints_le94a6c& operator[](const CStrId& key) { return *Find(key); }
};

struct UnkMinimapMarkers_le94a6c {
    UnkMinimapPoint_le94a6c** data;
    u32 count;

    UnkMinimapPoint_le94a6c* const* begin() const { return data; }
    UnkMinimapPoint_le94a6c* const* end() const { return data + count; }
};

struct UnkMinimapMap_le94a6c {
    u8 pad_0x0[0x6348];
    UnkMinimapRect bounds;
};

// This function's own view of the owner.
struct UnkMinimapOwner_le94a6c {
    u8 pad_0x0[0x68];
    UnkMinimapMap_le94a6c* map;
    u8 pad_0x70[0xa0];
    CStrId area;  // 0x110
    u8 pad_0x118[0xd63bd0];
    UnkMinimapRect area_bounds;  // 0xd63ce8
    UnkMinimapRect base_bounds;  // 0xd63cf8
    u8 pad_0xd63d08[0x28];
    UnkMinimapRect view;    // 0xd63d30
    UnkMinimapRect bounds;  // 0xd63d40
    u8 pad_0xd63d50[0x18];
    bool use_map;  // 0xd63d68
    u8 pad_0xd63d69[2];
    bool use_area;    // 0xd63d6b
    CVector3D focus;  // 0xd63d6c
    u8 pad_0xd63d78[0xc8];
    u8 hold_timer[0x386];  // 0xd63e40
    bool limit;            // 0xd641c6
    u8 pad_0xd641c7[0x19];
    UnkMinimapMarkers_le94a6c markers;  // 0xd641e0
    u8 pad_0xd641f0[0xb0];
    UnkMinimapPointMap_le94a6c area_points;  // 0xd642a0
};
static_assert(__builtin_offsetof(UnkMinimapOwner_le94a6c, area_bounds) == 0xd63ce8, "UnkMinimapOwner_le94a6c layout");
static_assert(__builtin_offsetof(UnkMinimapOwner_le94a6c, limit) == 0xd641c6, "UnkMinimapOwner_le94a6c layout");
static_assert(__builtin_offsetof(UnkMinimapOwner_le94a6c, area_points) == 0xd642a0, "UnkMinimapOwner_le94a6c layout");

static inline f32 Min(f32 a, f32 b) { return a < b ? a : b; }
static inline f32 Max(f32 a, f32 b) { return a > b ? a : b; }

// Grows a rectangle to take in another one.
static inline void TakeIn(UnkMinimapRect& b, const UnkMinimapRect& r) {
    f32 minX = Min(b.min_x, r.min_x);
    f32 minY = Min(b.min_y, r.min_y);
    f32 maxX = Max(b.max_x, r.max_x);
    f32 maxY = Max(b.max_y, r.max_y);
    b.min_x = minX;
    b.min_y = minY;
    b.max_x = maxX;
    b.max_y = maxY;
}

// Grows a rectangle to take in a point.
static inline void TakeIn(UnkMinimapRect& b, const UnkMinimapPoint_le94a6c& p) {
    f32 minX = Min(b.min_x, p.x);
    f32 minY = Min(b.min_y, p.y);
    b.min_x = minX;
    b.min_y = minY;
    f32 maxX = Max(b.max_x, p.x);
    f32 maxY = Max(b.max_y, p.y);
    b.max_x = maxX;
    b.max_y = maxY;
}

void fn_7100e94a6c(UnkMinimapOwner_le94a6c* self) {
    UnkMinimapRect& b = self->bounds;
    b = self->base_bounds;
    if (self->use_area)
        TakeIn(b, self->area_bounds);
    if (self->use_map) {
        UnkMinimapRect m = self->map->bounds;
        TakeIn(b, m);
    }
    UnkMinimapPointMap_le94a6c& points = self->area_points;
    if (points.Contains(self->area)) {
        for (const UnkMinimapPoint_le94a6c& p : points[self->area])
            TakeIn(b, p);
    }
    for (UnkMinimapPoint_le94a6c* marker : self->markers)
        TakeIn(b, *marker);
    if (!(b.max_x >= b.min_x && b.max_y >= b.min_y))
        b = UnkMinimapRect(0.0f, 0.0f, 0.0f, 0.0f);
    if (self->limit && !fn_710002fb70(self->hold_timer)) {
        CVector2D focus;
        fn_710007b430(&focus, &self->focus);
        f32 half_x = (self->view.max_x - self->view.min_x) * 0.5f;
        f32 half_y = (self->view.max_y - self->view.min_y) * 0.5f;
        const CVector2D low = {focus.x - half_x * 0.8f, focus.y - half_y * 0.8f};
        const f32 min_x = low.x + 900.0f;
        const f32 min_y = low.y + 900.0f;
        CVector2D focus_again;
        fn_710007b430(&focus_again, &self->focus);
        half_x = (self->view.max_x - self->view.min_x) * 0.5f;
        half_y = (self->view.max_y - self->view.min_y) * 0.5f;
        const CVector2D high = {focus_again.x + half_x * 0.8f, focus_again.y + half_y * 0.8f};
        const f32 max_x = high.x - 900.0f;
        const f32 max_y = high.y - 900.0f;
        const CVector2D limited = {Max(b.min_x, min_x), Max(b.min_y, min_y)};
        b.min_x = limited.x;
        b.min_y = limited.y;
        b.max_x = Min(b.max_x, max_x);
        b.max_y = Min(b.max_y, max_y);
    }
}
