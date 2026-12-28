// Unit 2565: sets the minimap grid up for a scenario: its origin and id, every cell's place, neighbours and whether
// the map uses it, the area the used cells cover, and an empty visited area; then loads the stored rows.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2565.h"
#include "types.h"

namespace {

// A bit per cell, set where the map leaves the cell out.
struct UnkCellBits_le789ec {
    u32 words[0x17d0];
    u32 count;

    bool Has(u32 index) const { return index < count; }
    bool Test(u32 index) const { return (words[index >> 5] & (1u << (index & 31))) != 0; }
};

}  // namespace

// A scenario's map as the caller gives it.
struct UnkMapSource_le789ec {
    base::global::CStrId id;
    UnkMapVec2 origin;  // 0x8
    UnkMapBounds area;  // 0x10
    UnkCellBits_le789ec unused;  // 0x20
};
static_assert(__builtin_offsetof(UnkMapSource_le789ec, unused.count) == 0x5f60, "UnkMapSource_le789ec layout");

struct UnkMinimapGrid_le78d08;
void fn_7100e78d08(UnkMinimapGrid_le78d08* self);

void fn_7100e789ec(UnkMapGrid* grid, const UnkMapSource_le789ec* source) {
    grid->origin.x = source->origin.x;
    grid->origin.y = source->origin.y;
    grid->id = source->id;
    grid->area = UnkMapBounds();
    for (u32 row = 0; row < UnkMapGrid::Rows; ++row) {
        for (u32 col = 0; col < UnkMapGrid::Cols; ++col) {
            const u32 index = row * UnkMapGrid::Cols + col;
            UnkMapCell& cell = grid->cells[index];
            const f32 originX = grid->origin.x;
            cell.pos.x = static_cast<f32>(col) * 100.0f + originX;
            cell.pos.y = static_cast<f32>(row) * 100.0f + grid->origin.y;
            cell.kind = 0;
            cell.visitedAt = 0.0f;
            cell.revealedAt = 0.0f;
            cell.field_0x41 = true;
            cell.field_0x42 = true;
            cell.used = source->unused.Has(index) && !source->unused.Test(index);
            cell.field_0x39 = false;
            if (cell.used)
                grid->area.AddCell(cell.pos);
            cell.prev_col = col != 0 ? &grid->cells[index - 1] : nullptr;
            cell.prev_row = row != 0 ? &grid->cells[index - UnkMapGrid::Cols] : nullptr;
            cell.next_col = col < UnkMapGrid::Cols - 1 ? &grid->cells[index + 1] : nullptr;
            cell.next_row = row < UnkMapGrid::Rows - 1 ? &grid->cells[index + UnkMapGrid::Cols] : nullptr;
        }
    }
    grid->visitedArea = UnkMapBounds();
    grid->field_0xd63bf8 = 0;
    fn_7100e78d08(reinterpret_cast<UnkMinimapGrid_le78d08*>(grid));
}
