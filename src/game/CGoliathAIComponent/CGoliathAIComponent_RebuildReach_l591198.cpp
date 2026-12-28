// CGoliathAIComponent's unit (tools/tu_map.py unit 844): rebuilds the reach shape (a 2D polygon collection)
// from the component's path: a band 800 above the path's two ends, closed by two quarter-circle arcs
// (fn_71003e6530), and a box beside them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/CCharClassGoliathAttack.h"
#include "game/UnkTU108.h"
#include "game/UnkTileOutline.h"
#include "game/UnkTilePoint.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "types.h"

using base::math::CVector2D;

struct UnkVec2;
struct UnkVec3_71003e6530;
struct UnkPointSet_b61;
void* fn_71003e6530(void* owner, const UnkVec2* origin, const UnkVec2* dir, void* sink, f32 radius, f32 limit);

static_assert(sizeof(UnkTileOutline) == 0x48, "UnkTileOutline placeholder layout");

struct UnkGoliathShape_l591198 {
    u8 pad_0x0[0x98];
    bool field_0x98;  // set once the outlines changed
};

// The tunables this reads.
struct UnkGoliathTunables_l591198 {
    u8 pad_0x0[0x34];
    f32 half_width;  // 0x34
    u8 pad_0x38[0x8];
    f32 height;  // 0x40
};

struct UnkGoliathAI_l591198 {
    void** vtable;
    u8 pad_0x8[0x60];
    UnkTilePoint* path;  // 0x68
    u32 path_count;      // 0x70
    u8 pad_0x74[0x20];
    bool path_closed;  // 0x94
    u8 pad_0x95[0x14a30 - 0x95];
    void* field_0x14a30;

    f32 vf_0x3c8() { return reinterpret_cast<f32 (*)(UnkGoliathAI_l591198*)>(vtable[0x3c8 / 8])(this); }

    // An open path has one segment fewer than points.
    u32 SegmentCount() const { return path_count - (!path_closed && path_count != 0); }
    // Segment `i`: from point i to the next one, the last wrapping round to the first.
    UnkSegment2D Segment(u32 i) const {
        const UnkTilePoint* start = &path[i];
        const UnkTilePoint* end = i + 1 == path_count ? &path[0] : &path[i + 1];
        return UnkSegment2D(*reinterpret_cast<const CVector2D*>(start), *reinterpret_cast<const CVector2D*>(end));
    }
};
static_assert(__builtin_offsetof(UnkGoliathAI_l591198, field_0x14a30) == 0x14a30, "UnkGoliathAI_l591198");

static inline void AddPoint(UnkTileOutline* outline, UnkTilePoint* point) {
    fn_7100118b94(outline, reinterpret_cast<UnkVec3_71003e6530*>(point));
}

// Appends the arc's point `i` to `outline`.
static inline void AddArcPoint(UnkTileOutline* outline, UnkTileOutline* arc, UnkTilePoint* point, u32 i) {
    const UnkTilePoint* p =
        static_cast<const UnkTilePoint*>(fn_7100118950(reinterpret_cast<UnkPointSet_b61*>(arc), i));
    point->x = p->x;
    point->y = p->y;
    point->z = p->z;
    AddPoint(outline, point);
}

static inline void ResetArc(UnkTileOutline* arc) {
    arc->field_0x28 = 0.0f;
    arc->points.Clear();
    arc->field_0x2c = false;
    arc->field_0x2d = true;
}

// A copy of `point`, made component by component.
static inline UnkVec2Result Copy(const CVector2D& point) {
    return UnkVec2Result(reinterpret_cast<const UnkVec2Result&>(point));
}

bool fn_7100591198(UnkGoliathAI_l591198* self, UnkGoliathShape_l591198* shape) {
    UnkTileOutlines* outlines = reinterpret_cast<UnkTileOutlines*>(shape);
    fn_7100d633ec(outlines);
    if (self->SegmentCount() == 0 || !self->field_0x14a30)
        return false;

    UnkTileOutline outline;
    UnkSegment2D first = self->Segment(0);
    UnkSegment2D last = self->Segment(self->SegmentCount() - 1);
    const UnkVec2Result left_end = Copy(first.start);
    const UnkVec2Result right_end = Copy(last.end);
    UnkVec2Result left_top(left_end);
    left_top.y += 800.0f;
    left_top.x += 200.0f;
    UnkVec2Result right_top(right_end);
    right_top.y += 800.0f;
    right_top.x -= 200.0f;
    {
        UnkTilePoint corner = {left_top.x, left_top.y, 0.0f};
        AddPoint(&outline, &corner);
        corner = {right_top.x, right_top.y, 0.0f};
        AddPoint(&outline, &corner);
    }

    UnkTileOutline arc;
    UnkVec2Result right(right_end);
    right.x -= 200.0f;
    {
        UnkTilePoint point;
        point = {0.0f, 1.5707964f, 0.0f};
        fn_71003e6530(self, reinterpret_cast<const UnkVec2*>(&right), reinterpret_cast<const UnkVec2*>(&point), &arc,
                      800.0f, self->vf_0x3c8());
        for (s32 i = 0; i < (s32)arc.points.count; ++i)
            AddArcPoint(&outline, &arc, &point, i);
    }

    ResetArc(&arc);
    UnkVec2Result left(left_end);
    left.x += 200.0f;
    {
        UnkTilePoint point;
        point = {0.0f, -1.5707964f, 0.0f};
        fn_71003e6530(self, reinterpret_cast<const UnkVec2*>(&left), reinterpret_cast<const UnkVec2*>(&point), &arc,
                      800.0f, self->vf_0x3c8());
        for (s32 i = arc.points.count; i > 0;) {
            --i;
            AddArcPoint(&outline, &arc, &point, i);
        }
    }
    fn_7100119f98(&outline, true);
    fn_7100d62d40(outlines, &outline);

    UnkTileOutline box;
    UnkTilePoint corner;
    const UnkGoliathTunables_l591198& tunables = reinterpret_cast<const UnkGoliathTunables_l591198&>(g_tunable_char_class_goliath_attack);
    UnkVec2Result base(left);
    base.x -= tunables.half_width + 800.0f + 150.0f;
    corner = {base.x, base.y, 0.0f};
    AddPoint(&box, &corner);
    corner = {base.x, tunables.height + base.y, 0.0f};
    AddPoint(&box, &corner);
    UnkVec2Result top(right);
    top.x += tunables.half_width + 800.0f - 150.0f;
    top.y += tunables.height;
    corner = {top.x, top.y, 0.0f};
    AddPoint(&box, &corner);
    corner = {top.x, top.y - tunables.height, 0.0f};
    AddPoint(&box, &corner);
    fn_7100119f98(&box, true);
    fn_7100d62d40(outlines, &box);
    shape->field_0x98 = true;
    return true;
}
