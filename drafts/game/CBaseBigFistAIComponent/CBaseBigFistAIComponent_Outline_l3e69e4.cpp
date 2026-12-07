// CBaseBigFistAIComponent's unit: builds the fist's reach outline at a position: the corners of a band
// above it widened by the fist's sizes, then a quarter-circle arc (fn_71003e6530) on the facing side.
// Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "game/UnkTU108.h"
#include "game/UnkTileOutline.h"
#include "game/UnkTilePoint.h"
#include "game/UnkVec2.h"
#include "types.h"

struct UnkVec3_71003e6530;
void* fn_71003e6530(void* owner, const UnkVec2* origin, const UnkVec2* dir, void* sink, f32 radius, f32 limit);

struct UnkBigFistFist_l3e69e4 {
    u8 pad_0x0[0x524];
    f32 offset;  // 0x524
    f32 width;   // 0x528
};

struct UnkBigFistComponent_l3e69e4 {
    void** vtable;
    u8 pad_0x8[0x13c0];
    f32 right_range;  // 0x13c8
    f32 left_range;   // 0x13cc
    u8 pad_0x13d0[0x135e0];
    UnkBigFistFist_l3e69e4* fist;  // 0x149b0

    f32 vf_0x3c8() { return reinterpret_cast<f32 (*)(UnkBigFistComponent_l3e69e4*)>(vtable[0x3c8 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkBigFistComponent_l3e69e4, right_range) == 0x13c8, "");
static_assert(__builtin_offsetof(UnkBigFistComponent_l3e69e4, fist) == 0x149b0, "");

// -1, 0 or 1 by the sign of `v`.
static inline f32 Sign(f32 v) {
    return (f32)((v > 0.0f) - (v < 0.0f));
}

static inline bool NearlyZero(f32 v) {
    return v + 0.001f >= 0.0f && v - 0.001f <= 0.0f;
}

static inline void AddPoint(UnkTileOutline* outline, UnkTilePoint* point) {
    fn_7100118b94(outline, reinterpret_cast<UnkVec3_71003e6530*>(point));
}

void fn_71003e69e4(UnkBigFistComponent_l3e69e4* self, f32 height, f32 near_reach, f32 extra,
                   const base::math::CVector2D* pos, const UnkVec2* dir, UnkTileOutline* outline) {
    UnkBigFistFist_l3e69e4* fist = self->fist;
    if (!fist)
        return;

    f32 offset = fist->offset;
    f32 width = fist->width;
    f32 top = height + -2.0f;
    UnkTilePoint point;
    base::math::CVector2D base = *pos;
    base.y += 1.0f;
    f32 x = base.x;
    f32 base_y = base.y;

    f32 reach = self->vf_0x3c8();
    if ((self->left_range < self->vf_0x3c8() && dir->y < 0.0f) ||
        (self->right_range < self->vf_0x3c8() && dir->y > 0.0f))
        reach = near_reach;

    f32 band_top = top + base_y;
    f32 limit = reach - width;

    point = {x - offset * Sign(dir->y), band_top, 0.0f};
    f32 inner_x = point.x;
    AddPoint(outline, &point);

    base::math::CVector2D origin = base;
    f32 span = offset + width;
    if (!NearlyZero(span)) {
        point = {inner_x + span * Sign(dir->y), band_top, 0.0f};
        AddPoint(outline, &point);
    }

    origin.x = (width + extra) * Sign(dir->y) + x;
    fn_71003e6530(self, reinterpret_cast<const UnkVec2*>(&origin), dir, outline, near_reach, limit);

    point = {x - offset * Sign(dir->y), base_y, 0.0f};
    AddPoint(outline, &point);
    fn_7100119f98(outline, true);
}
