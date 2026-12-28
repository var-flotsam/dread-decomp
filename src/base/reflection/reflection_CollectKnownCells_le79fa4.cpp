// Unit 2565: lists the indices of the minimap cells of any kind but 0 that a rectangle covers, up to a maximum.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkMinimapRect.h"
#include "game/UnkTU2565.h"
#include "types.h"

// Whether a walk that stands at `at` goes on: it has not passed `last` and the list has room.
static inline bool IsMore(u32 at, u32 last, u32 count, u32 max) {
    return at <= last && count < max;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100e79fa4(void* self, const UnkMinimapRect* view, u32 max, u32* count, void* out) {
    const UnkMapGrid* grid = static_cast<const UnkMapGrid*>(self);
    const UnkMapBounds* rect = reinterpret_cast<const UnkMapBounds*>(view);
    u32* indices = static_cast<u32*>(out);

    *count = 0;
    const UnkMapVec2 from = rect->min - grid->origin;
    const u32 firstCol = ToMapCell(from.x + 1.0f, 0.0f, 649.0f);
    const UnkMapVec2 to = rect->max - grid->origin;
    const u32 lastCol = ToMapCell(to.x - 1.0f, static_cast<f32>(firstCol), 649.0f);
    const u32 firstRow = ToMapCell(from.y + 50.0f, 0.0f, 299.0f);
    const u32 lastRow = ToMapCell(to.y - 50.0f, static_cast<f32>(firstRow), 299.0f);
    for (u32 row = firstRow; IsMore(row, lastRow, *count, max); ++row) {
        for (u32 col = firstCol; col <= lastCol; ++col) {
            if (*count >= max)
                break;
            const u32 index = row * UnkMapGrid::Cols + col;
            if (grid->cells[index].kind)
                indices[(*count)++] = index;
        }
    }
}
