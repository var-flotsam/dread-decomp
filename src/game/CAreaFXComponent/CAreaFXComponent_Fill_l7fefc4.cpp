// CAreaFXComponent unit (tools/tu_map.py unit 1263): fits the area's rectangle to the scenario's collision, spawns the
// effects along its edges, then five columns of effects across it. Returns the fitted rectangle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/math/CVector.h"
#include "game/CAreaFXComponent.h"
#include "game/UnkGameManager.h"
#include "types.h"

using base::math::CVector2D;

struct UnkAreaFXSpawner;
struct UnkAreaFX_l80151c;
struct UnkTree;

struct UnkAreaFXActor_l7fefc4 {
    u8 pad_0x0[0x1f8];
    void* collision;  // 0x1f8
};

struct UnkAreaFX_l7fefc4 {
    u8 pad_0x0[0x30];
    UnkAreaFXActor_l7fefc4* owner;  // 0x30
};

UnkAreaFXRecord_A5_b66 fn_71007ffce8(UnkNoArg self, UnkAreaFXRecord_A5_b66 area, UnkTree* tree, CVector2D* offset);
void fn_71008008b0(UnkAreaFXSpawner* self, UnkAreaFXRecord_A5_b66 rect, UnkTree* tree);
void fn_7100800d78(UnkAreaFX_l80151c* self, UnkAreaFXRecord_A5_b66 rect, UnkTree* tree);
void fn_7100801344(UnkAreaFXSpawner* self, const f32* color, bool forced);

// A rectangle of effects, passed by value like the area's own.
struct UnkAreaFXColumn_l7fefc4 {
    f32 left;
    f32 bottom;
    f32 right;
    f32 top;

    UnkAreaFXColumn_l7fefc4(f32 l, f32 b, f32 r, f32 t) : left(l), bottom(b), right(r), top(t) {}
    UnkAreaFXColumn_l7fefc4(const UnkAreaFXColumn_l7fefc4& other)
        : left(other.left), bottom(other.bottom), right(other.right), top(other.top) {}
};

static inline void Spawn(UnkAreaFX_l7fefc4* self, UnkAreaFXColumn_l7fefc4 column) {
    fn_7100801344(reinterpret_cast<UnkAreaFXSpawner*>(self), &column.left, false);
}

static inline void Assign(UnkAreaFXRecord_A5_b66* to, const UnkAreaFXRecord_A5_b66& from) {
    to->field_0x0 = from.field_0x0;
    to->field_0x4 = from.field_0x4;
    to->field_0x8 = from.field_0x8;
    to->field_0xc = from.field_0xc;
}

UnkAreaFXRecord_A5_b66 fn_71007fefc4(UnkAreaFX_l7fefc4* self, UnkAreaFXRecord_A5_b66 rect, CVector2D* offset) {
    UnkGameManagerSub_0x608* scenario = g_unk_7101d47310->field_0x608;
    if (UnkTree* tree = scenario ? static_cast<UnkTree*>(scenario->field_0x820) : nullptr) {
        UnkAreaFXRecord_A5_b66 fitted = fn_71007ffce8(UnkNoArg(), rect, tree, offset);
        if (self->owner->collision)
            Assign(&rect, fitted);
        else
            *offset = CVector2D{0.0f, 0.0f};
        fn_71008008b0(reinterpret_cast<UnkAreaFXSpawner*>(self), rect, tree);
        fn_7100800d78(reinterpret_cast<UnkAreaFX_l80151c*>(self), rect, tree);
    }

    // Five columns, each a fifth of the width, from the left edge to the right one: the whole rectangle shrunk about
    // its center, then moved to the left edge.
    const f32 low[2] = {rect.field_0x0, rect.field_0x4};
    const f32 high[2] = {rect.field_0x8, rect.field_0xc};
    const f32 center[2] = {(low[0] + high[0]) * 0.5f, (low[1] + high[1]) * 0.5f};
    const f32 half_column = (high[0] - low[0]) / 10.0f;
    const f32 step_x = half_column + half_column;
    const f32 scale[2] = {0.2f, 1.0f};
    f32 column_low[2];
    f32 column_high[2];
    for (u32 axis = 0; axis < 2; ++axis)
        column_low[axis] = center[axis] + (low[axis] - center[axis]) * scale[axis];
    for (u32 axis = 0; axis < 2; ++axis)
        column_high[axis] = center[axis] + (high[axis] - center[axis]) * scale[axis];
    const f32 shift[2] = {half_column + (low[0] - center[0]), 0.0f};
    for (u32 axis = 0; axis < 2; ++axis)
        column_low[axis] = column_low[axis] + shift[axis];
    for (u32 axis = 0; axis < 2; ++axis)
        column_high[axis] = column_high[axis] + shift[axis];
    for (u32 i = 0; i < 5; ++i) {
        Spawn(self, UnkAreaFXColumn_l7fefc4(column_low[0], column_low[1], column_high[0], column_high[1]));
        column_low[0] += step_x;
        column_high[0] += step_x;
    }
    return rect;
}
