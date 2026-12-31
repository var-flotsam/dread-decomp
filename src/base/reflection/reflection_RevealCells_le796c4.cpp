// Unit 2565: reveals the minimap cells a rectangle covers: those that no blocking shape holds become seen, and those
// within the player's box (or left out of the map) visited; the blocked ones are marked. Stores the changed rows.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "game/UnkGfxFrameSource.h"
#include "game/UnkMinimapRect.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2565.h"
#include "types.h"

struct UnkMapShapeBox {
    f32 min_x, min_y, min_z;
    f32 max_x, max_y, max_z;

    bool Touches(const UnkMinimapRect& rect) const {
        return max_x >= rect.min_x && min_x <= rect.max_x && max_y >= rect.min_y && min_y <= rect.max_y;
    }
};

// A shape that hides the cells whose centre it holds.
struct UnkMapShape {
    virtual ~UnkMapShape();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual UnkMapShapeBox GetBox(const void* place) const;
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual bool Contains(const UnkMapVec2& point) const;

    u8 place[1];  // 0x8
};

// A box by its centre and half its size and half a cell more.
struct UnkMapNearBox {
    bool hasWidth;
    bool hasHeight;
    UnkMapVec2 center;
    UnkMapVec2 reach;

    explicit UnkMapNearBox(const UnkMinimapRect& box) {
        const f32 left = box.min_x;
        const f32 right = box.max_x;
        hasWidth = !(right <= left);
        center.x = (left + right) * 0.5f;
        reach.x = (right - left) * 0.5f + 50.0f;
        const f32 bottom = box.min_y;
        const f32 top = box.max_y;
        hasHeight = !(top <= bottom);
        center.y = (bottom + top) * 0.5f;
        reach.y = (top - bottom) * 0.5f + 50.0f;
    }
    // Never for an empty box.
    bool Contains(const UnkMapVec2& point) const {
        return hasWidth & hasHeight & (fabsf(center.x - point.x) < reach.x) & (fabsf(center.y - point.y) < reach.y);
    }
};

struct UnkMapShapeList : base::UnkCountedArray<UnkMapShape*, 10> {
    UnkMapShapeList() { count = 0; }
    void Add(UnkMapShape* shape) {
        const u32 last = count;
        begin()[last] = shape;
        count = last + 1;
    }
    bool Contains(const UnkMapVec2& point) {
        for (UnkMapShape* shape : *this) {
            if (shape->Contains(point))
                return true;
        }
        return false;
    }
};

// CLEANUP(steering): empty loop: the one over the rows at the end keeps their count in memory in the loops before it
void fn_7100e796c4(void* target, const UnkBox_e9bf60* box, const UnkBox_e9bf60* bounds) {
    UnkMapGrid* grid = static_cast<UnkMapGrid*>(target);
    const UnkMinimapRect& view = *reinterpret_cast<const UnkMinimapRect*>(bounds);

    const UnkMapNearBox near(*reinterpret_cast<const UnkMinimapRect*>(box));
    const UnkMapCellRange range = grid->CellsIn(view);
    UnkMapShapeList blocking;
    for (UnkMapShape **it = grid->field_0xd63bf0, **end = it + grid->field_0xd63bf8; it != end; ++it) {
        UnkMapShape* shape = *it;
        if (shape->GetBox(shape->place).Touches(view))
            blocking.Add(shape);
    }

    const f32 now = g_unk_7101d47328->field_0x2c;
    UnkMapRows rows;
    for (u32 row = range.firstRow; row <= range.lastRow; ++row) {
        bool changed = false;
        for (u32 col = range.firstCol; col <= range.lastCol; ++col) {
            UnkMapCell& cell = grid->cells[row * UnkMapGrid::Cols + col];
            const UnkMapVec2 center = cell.Center();
            if (blocking.Contains(center)) {
                if (cell.field_0x39 != 1) {
                    cell.field_0x39 = 1;
                    cell.MarkForLinks();
                }
            } else if (cell.kind <= 5) {
                if (cell.kind != 4) {
                    cell.kind = 4;
                    cell.visitedAt = now;
                    grid->AddVisited(cell);
                    cell.MarkForRefresh();
                    changed = true;
                }
                if (near.Contains(center)) {
                    cell.kind = 6;
                    cell.revealedAt = now;
                    changed = true;
                }
                if (!cell.used) {
                    cell.kind = 6;
                    changed = true;
                }
            }
        }
        if (changed)
            rows.Add(row);
    }
    StoreRowTexts(grid, rows);
    for (const u32* row = rows.begin(); row != rows.end(); ++row) {
    }
}
