// Unit 110 (2D geometry): a segment against an axis-aligned box: the points where it enters and leaves the
// box, each with the normal of the side crossed. With `inside`, a segment that starts in the box without
// crossing it counts too, at its middle.
#include "base/math/CVector.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkBox2D.h"
#include "game/UnkContact2D.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

// The side opposite to the given one, and a side's outward normal (left, right, top, bottom).
u32 fn_710010d00c(u32 side);
const CVector2D* fn_710010cffc(u32 side);

// The contact points found: a count, then the points.
struct UnkContactList_l128510 {
    u32 count;
    UnkContact2D points[2];

    // The point at `index`, the points up to it zeroed and counted first when it lies past the count.
    UnkContact2D& At(u32 index) {
        if (count <= index) {
            __builtin_memset(&points[count], 0, (index - count + 1) * sizeof(UnkContact2D));
            count = index + 1;
        }
        return points[index];
    }

    void Add(const UnkVec2Result& p, const CVector2D& side_normal, const UnkVec2Result& normal) {
        UnkContact2D c;
        c.param = 0.0f;
        c.flags = 0;
        c.SetPoint(p.x, p.y);
        c.SetNormalA(side_normal);
        c.SetNormalB(normal);
        points[count] = c;
        count++;
    }
};
static_assert(__builtin_offsetof(UnkContactList_l128510, points[1]) == 0x30, "UnkContactList_l128510 layout");

// Whether the crossed part is empty or lies past either end of the segment.
static inline bool IsOffSegment(f32 enter, f32 leave) {
    return leave < 0.0f || (enter > leave || enter > 1.0f);
}

static inline UnkVec2Result PointAt(const UnkSegment2D* seg, f32 x, f32 y) {
    return UnkVec2Result(x + seg->start.x, y + seg->start.y);
}

static inline bool IsBetween(f32 v, f32 low, f32 high) {
    return v >= low && v <= high;
}

static inline bool StartsInside(const UnkBox2D* box, const UnkSegment2D* seg) {
    return IsBetween(seg->start.x, box->x0, box->x1) && IsBetween(seg->start.y, box->y0, box->y1);
}

bool fn_7100128510(const UnkBox2D* box, const UnkSegment2D* seg, UnkContactBuffer<2>* out, bool inside) {
    UnkContactList_l128510* list = reinterpret_cast<UnkContactList_l128510*>(out);
    // A segment of no length hits nothing.
    if (seg->start.x - g_unk_7101647774 <= seg->end.x && seg->start.x + g_unk_7101647774 >= seg->end.x &&
        seg->start.y - g_unk_7101647774 <= seg->end.y && seg->start.y + g_unk_7101647774 >= seg->end.y)
        return false;

    f32 dx = seg->end.x - seg->start.x;
    f32 dy = seg->end.y - seg->start.y;
    f32 inv_x = 1.0f / dx;
    f32 inv_y = 1.0f / dy;

    // Where along the segment each side's line is crossed.
    f32 t[4];
    t[0] = inv_x * (box->x0 - seg->start.x);
    t[1] = inv_x * (box->x1 - seg->start.x);
    t[3] = inv_y * (box->y0 - seg->start.y);
    t[2] = inv_y * (box->y1 - seg->start.y);

    u32 near_x = t[0] <= t[1] ? 0 : 1;
    u32 near_y = t[2] <= t[3] ? 2 : 3;
    u32 enter_side = t[near_x] >= t[near_y] ? near_x : near_y;
    u32 leave_side = t[fn_710010d00c(near_x)] <= t[fn_710010d00c(near_y)] ? fn_710010d00c(near_x) : fn_710010d00c(near_y);

    f32 enter = t[enter_side];
    f32 leave = t[leave_side];

    if (IsOffSegment(enter, leave)) {
        if (inside && StartsInside(box, seg)) {
            list->At(0).SetPoint((seg->start.x + seg->end.x) * 0.5f, (seg->start.y + seg->end.y) * 0.5f);
            return true;
        }
        return false;
    }

    list->count = 0;
    UnkVec2Result normal = fn_7100125e78(seg);
    f32 enter_y = dy * enter;
    f32 enter_x = dx * enter;
    f32 leave_x = dx * leave;
    f32 leave_y = dy * leave;
    if (enter >= 0.0f)
        list->Add(PointAt(seg, enter_x, enter_y), *fn_710010cffc(enter_side), normal);
    if (leave >= 0.0f && leave <= 1.0f)
        list->Add(PointAt(seg, leave_x, leave_y), *fn_710010cffc(leave_side), normal);
    return list->count != 0;
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
