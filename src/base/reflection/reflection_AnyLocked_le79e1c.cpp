// Unit 2565: whether a rectangle covers any used cell of the 650 x 300 grid (cells of 100 units) whose kind is 6.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

namespace {

struct UnkVec2_le79e1c {
    f32 x, y;
};

inline UnkVec2_le79e1c operator-(const UnkVec2_le79e1c& a, const UnkVec2_le79e1c& b) {
    return {a.x - b.x, a.y - b.y};
}

struct UnkCell_le79e1c {
    u8 pad_0x0[0x8];
    u8 kind;  // 0x8
    u8 pad_0x9[0x2f];
    bool used;  // 0x38
    u8 pad_0x39[0xf];
};
static_assert(sizeof(UnkCell_le79e1c) == 0x48, "UnkCell_le79e1c layout");

// The value kept between lo and hi.
inline f32 Clamp(f32 v, f32 lo, f32 hi) {
    return !(v <= lo) ? (!(v >= hi) ? v : hi) : lo;
}

inline u32 ToCell(f32 v, f32 lo, f32 hi) {
    return static_cast<u32>(__builtin_floorf(Clamp(v * 0.01f, lo, hi)));
}

}  // namespace

struct UnkRect_le79e1c {
    UnkVec2_le79e1c min, max;
};

struct UnkGrid_le79e1c {
    UnkCell_le79e1c cells[300 * 650];
    UnkVec2_le79e1c origin;  // 0xd63bc0

    bool IsLocked(u32 col, u32 row) const {
        return cells[row * 650 + col].used && cells[row * 650 + col].kind == 6;
    }
};
static_assert(__builtin_offsetof(UnkGrid_le79e1c, origin) == 0xd63bc0, "UnkGrid_le79e1c layout");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100e79e1c(UnkGrid_le79e1c* grid, const UnkRect_le79e1c* rect) {
    UnkVec2_le79e1c from = rect->min - grid->origin;
    u32 firstCol = ToCell(from.x + 1.0f, 0.0f, 649.0f);
    f32 toY = rect->max.y - grid->origin.y;
    f32 toX = rect->max.x - grid->origin.x;
    u32 lastCol = ToCell(toX - 1.0f, static_cast<f32>(firstCol), 649.0f);
    u32 firstRow = ToCell(from.y + 50.0f, 0.0f, 299.0f);
    u32 lastRow = ToCell(toY - 50.0f, static_cast<f32>(firstRow), 299.0f);

    s32 count = 0;
    for (u32 row = firstRow; row <= lastRow; ++row) {
        for (u32 col = firstCol; col <= lastCol; ++col)
            count += grid->IsLocked(col, row);
    }
    return count > 0;
}
