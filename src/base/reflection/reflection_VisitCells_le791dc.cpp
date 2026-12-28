// Unit 2565: raises (or, forced, sets) the kind of the minimap cells a visitor accepts among those its rectangle
// covers, notes when they were visited and revealed, marks them and their neighbours, and stores the changed rows.
// Lists every covered cell when asked; returns how many it listed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkMinimapRect.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2565.h"
#include "types.h"

struct UnkGfxFrameSource {
    u8 unk_0x0[0x2c];
    f32 field_0x2c;
    f32 field_0x30;
};

namespace {

// The visitor as this function calls it: the shape that picks the cells.
struct UnkCellShape_le791dc {
    virtual ~UnkCellShape_le791dc();
    virtual UnkMinimapRect GetBounds() const;
    virtual bool Contains(const UnkMapVec2& point) const;
};

}  // namespace

struct UnkUnit2565Visitor;

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
u32 fn_7100e791dc(void* self, UnkUnit2565Visitor* visitor, u8 kind, bool force, void* extra) {
    UnkMapGrid* grid = static_cast<UnkMapGrid*>(self);
    const UnkCellShape_le791dc* shape = reinterpret_cast<const UnkCellShape_le791dc*>(visitor);
    u32* listed = static_cast<u32*>(extra);

    const f32 now = g_unk_7101d47328->field_0x2c;
    const UnkMapCellRange range = grid->CellsIn(shape->GetBounds());
    UnkMapRows rows;
    u32 coveredCells = 0;
    for (u32 row = range.firstRow; row <= range.lastRow; ++row) {
        bool changed = false;
        for (u32 col = range.firstCol; col <= range.lastCol; ++col) {
            const u32 index = row * UnkMapGrid::Cols + col;
            UnkMapCell& cell = grid->cells[index];
            const UnkMapVec2 center = cell.Center();
            if (listed)
                listed[coveredCells++] = index;
            if (!shape->Contains(center))
                continue;
            const u8 oldKind = cell.kind;
            if (!(oldKind < kind || force))
                continue;
            changed = oldKind != kind;
            if (kind >= 4) {
                if (kind == 6)
                    cell.revealedAt = now;
                if (oldKind <= 3)
                    cell.visitedAt = now;
                grid->AddVisited(cell);
            } else {
                cell.visitedAt = 0.0f;
                cell.revealedAt = 0.0f;
                cell.MarkForLinks();
            }
            cell.kind = kind;
            cell.MarkForRefresh();
        }
        if (changed)
            rows.Add(row);
    }
    StoreRowTexts(grid, rows);
    return coveredCells;
}
