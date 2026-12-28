// Unit 2565: over the cells of the 650 x 300 grid (100 units each) that a rectangle covers, whether the share
// whose kind is above 3 reaches a threshold; stores the largest cell value too when asked.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

namespace {

struct UnkCell_le79c64 {
    u8 pad_0x0[0x8];
    u8 kind;  // 0x8
    u8 pad_0x9[0x3];
    f32 value;  // 0xc
    u8 pad_0x10[0x38];
};
static_assert(sizeof(UnkCell_le79c64) == 0x48, "UnkCell_le79c64 layout");

}  // namespace

// The grid and the rectangle, under the names the caller (src/game/UnkTU2566/UnkTU2566_Visible_le98768.cpp) gives
// them.
struct UnkMinimapView_le98768 {
    UnkCell_le79c64 cells[300 * 650];
    f32 originX;  // 0xd63bc0
    f32 originY;
};
static_assert(__builtin_offsetof(UnkMinimapView_le98768, originX) == 0xd63bc0, "UnkMinimapView_le98768 layout");

struct UnkArea_le98768;

namespace {

// The rectangle as this function reads it.
struct UnkBox_le79c64 {
    f32 minX;
    f32 minY;
    f32 maxX;
    f32 maxY;
};

// The value kept between lo and hi.
inline f32 Clamp(f32 v, f32 lo, f32 hi) {
    return !(v <= lo) ? (!(v >= hi) ? v : hi) : lo;
}

inline u32 ToCell(f32 v, f32 lo, f32 hi) {
    return static_cast<u32>(__builtin_floorf(Clamp(v * 0.01f, lo, hi)));
}

}  // namespace

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100e79c64(UnkMinimapView_le98768* self, const UnkArea_le98768* rect, void* arg, f32 scale) {
    const UnkBox_le79c64* area = reinterpret_cast<const UnkBox_le79c64*>(rect);
    f32* outLargest = static_cast<f32*>(arg);

    u32 firstCol = ToCell(area->minX - self->originX + 1.0f, 0.0f, 649.0f);
    u32 lastCol = ToCell(area->maxX - self->originX - 1.0f, static_cast<f32>(firstCol), 649.0f);
    f32 fromY = area->minY - self->originY;
    f32 toY = area->maxY - self->originY;
    u32 firstRow = ToCell(fromY + 50.0f, 0.0f, 299.0f);
    u32 lastRow = ToCell(toY - 50.0f, static_cast<f32>(firstRow), 299.0f);

    s32 revealed = 0;
    s32 count = 0;
    f32 largest = 0.0f;
    for (u32 row = firstRow; row <= lastRow; ++row) {
        for (u32 col = firstCol; col <= lastCol; ++col) {
            const UnkCell_le79c64& cell = self->cells[row * 650 + col];
            if (cell.kind > 3)
                ++revealed;
            if (outLargest)
                largest = largest > cell.value ? largest : cell.value;
            ++count;
        }
    }
    if (outLargest)
        *outLargest = largest;
    return static_cast<f32>(revealed) / static_cast<f32>(count) >= scale;
}
