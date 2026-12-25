// Unit 2566 (minimap manager): places the arrow that points from the view's edge to a place out of sight. The arrow
// sits where the line to the place crosses the edge, fades in as the place gets near and turns to face it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkBox2D.h"
#include "game/UnkContact2D.h"
#include "game/UnkMinimapManagerView.h"
#include "game/UnkMinimapRect.h"
#include "game/UnkSweep2D.h"
#include "game/UnkTU2567.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

struct UnkPlaceFade_e8bd74 {
    u8 pad_0x0[0xd0];
    f32 value;  // 0xd0
    u8 pad_0xd4;
    bool finished;  // 0xd5
};

// The place with the fade of its arrow, and the arrow with its angle.
struct UnkPlaceView_e8bd74 {
    u8 pad_0x0[0x2c];
    UnkMinimapRect box;  // 0x2c
    u8 pad_0x3c[0x4];
    UnkPlaceFade_e8bd74 fade;  // 0x40
};

struct UnkArrowView_e8bd74 {
    u8 pad_0x0[0x2c];
    f32 angle;  // 0x2c
};

inline CVector2D CenterOf(const UnkMinimapRect& box) {
    return CVector2D{(box.min_x + box.max_x) * 0.5f, (box.min_y + box.max_y) * 0.5f};
}

// Moves each side of the box out by `margin`.
inline void Widen(UnkBox2D& box, f32 margin) {
    box.x0 -= margin;
    box.y0 -= margin;
    box.x1 += margin;
    box.y1 += margin;
}

inline CVector2D Along(const UnkVec2Result& direction, f32 length) {
    return CVector2D{direction.x * length, direction.y * length};
}

inline CVector2D ClampInto(const UnkBox2D& box, const CVector2D& p) {
    CVector2D out = p;
    out.x = out.x > box.x0 ? out.x : box.x0;
    out.y = out.y > box.y0 ? out.y : box.y0;
    out.x = out.x < box.x1 ? out.x : box.x1;
    out.y = out.y < box.y1 ? out.y : box.y1;
    return out;
}

inline CVector2D Mix(const CVector2D& from, const CVector2D& to, f32 t) {
    if (t >= 1.0f)
        return to;
    return from * (1.0f - t) + to * t;
}

inline f32 Saturate(f32 v) {
    if (v <= 0.0f)
        return 0.0f;
    return !(v >= 1.0f) ? v : 1.0f;
}

// Moves the arrow and its box to `to`, unless it is there already.
inline void MoveArrow(UnkMinimapNodeItem* arrow, const CVector2D& to) {
    if (arrow->center.x - g_unk_7101647774 > to.x || arrow->center.x + g_unk_7101647774 < to.x ||
        arrow->center.y - g_unk_7101647774 > to.y || arrow->center.y + g_unk_7101647774 < to.y) {
        const f32 dx = to.x - arrow->center.x;
        const f32 dy = to.y - arrow->center.y;
        arrow->box.min_x = dx + arrow->box.min_x;
        arrow->box.min_y = dy + arrow->box.min_y;
        arrow->box.max_x = dx + arrow->box.max_x;
        arrow->box.max_y = dy + arrow->box.max_y;
        arrow->center.x = to.x;
        arrow->center.y = to.y;
    }
}

// NON_MATCHING(minor): two pairs of independent instructions in the first block come in another order.
void fn_7100e8bd74(UnkMinimapPlace* place, const UnkMinimapRect* view, UnkMinimapNodeItem* arrow) {
    UnkPlaceView_e8bd74* target = reinterpret_cast<UnkPlaceView_e8bd74*>(place);

    UnkBox2D inner = {view->min_x, view->min_y, view->max_x, view->max_y};
    Widen(inner, -250.0f);
    UnkBox2D edge = inner;
    Widen(edge, 50.0f);

    // The line runs from the place to the view: to its nearest point close by, to its middle far away.
    const CVector2D middle = CenterOf(*view);
    const CVector2D from = CenterOf(target->box);
    const CVector2D nearest = ClampInto(inner, from);
    const f32 far = LengthSq(from - middle) / (10000.0f * 10000.0f);
    UnkSweep2D line;
    line.start = from;
    line.end = Mix(nearest, middle, far < 1.0f ? far : 1.0f);
    line.delta = line.end - line.start;
    const UnkVec2Result direction = fn_7100125a64(&line);

    UnkContact2D contact = {};
    CVector2D crossing = {0.0f, 0.0f};
    if (fn_710012b7f0(&line, &edge, &contact, 2)) {
        CVector2D point;
        fn_710007b430(&point, &contact.point);
        crossing = point;
    }

    const f32 distance = Length(crossing - CenterOf(target->box)) + 150.0f;
    UnkPlaceFade_e8bd74* fade = &target->fade;
    fn_7100eb7358(fade, distance > 400.0f, 0);
    f32 value = fade->value;
    if (!fade->finished) {
        const f32 wanted = 1.0f - Saturate((distance - 300.0f) / 100.0f);
        for (u32 steps = 10; steps != 0 && value < wanted; --steps) {
            fn_7100eb7470(fade, 0.05f);
            value = fade->value;
        }
    }

    MoveArrow(arrow, crossing - Along(direction, value * 400.0f) + CVector2D{0.0f, -250.0f});

    UnkArrowView_e8bd74* turned = reinterpret_cast<UnkArrowView_e8bd74*>(arrow);
    turned->angle = acosf(direction.x * 0.0f + direction.y);
    if (direction.x > 0.0f)
        turned->angle = 6.2831855f - turned->angle;
}
