#pragma once

// UnkTU2565: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2565,
// 0x7100e768b0-0x7100e7cdfc). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/UnkCountedArray.h"
#include "base/global/CStrId.h"
#include "game/UnkTUProperty.h"
#include "types.h"

namespace base {
struct IAllocator;
}
struct UnkBox_e9bf60;
struct UnkReflType;
struct UnkTUHeader;
struct UnkCharMap;
void fn_7100e768b0(UnkCharMap* self, const char* chars, u64 count, u32 step, base::IAllocator* allocator,
                   u32 flags);
void fn_7100e76a5c(void* self);
void fn_7100e76c50();
void fn_7100e77234();
void fn_7100e77a0c();

// Wraps `arg` in a small visitor and visits the items of `kind` with it; returns the item count
// (src/game/UnkUnit2565/UnkUnit2565_Visit.cpp).
u32 fn_7100e791a4(void* self, void* arg, u32 kind, bool flag, void* extra);

extern UnkCharMap g_unk_71727c8f58;
extern char g_unk_71727c8f80;
extern char g_unk_71727c8f81;
extern char g_unk_71727c90c0;
extern char g_unk_71727c90c1;
extern char g_unk_71727c9200;
extern char g_unk_71727c9201;
extern char g_unk_71727c9378;
extern char g_unk_71727c94b8;
UnkReflType* fn_7100e76a98();
UnkReflType* fn_7100e76b74();
UnkReflType* fn_7100e77158();
UnkReflType* fn_7100e7773c();
extern UnkReflType g_unk_71727c8f88;
extern UnkReflType g_unk_71727c90c8;
extern UnkReflType g_unk_71727c9208;
extern UnkReflType g_type_CMinimapGrid_SGridDef;
extern UnkTUHeader g_unk_71727c9948 __attribute__((visibility("hidden")));
void fn_7100e77818(UnkReflType* self, const base::global::CStrId& name, void* a, void* b);
void fn_7100e76fd4(UnkReflType* self, const base::global::CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
void fn_7100e775b8(UnkReflType* self, const base::global::CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
void fn_7100e77d68(UnkReflType* self, const base::global::CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
extern UnkPropertyEx<> g_unk_71727c94c0;
void fn_7100e796c4(void* target, const UnkBox_e9bf60* box, const UnkBox_e9bf60* bounds);

// The minimap's grid as this unit reads it: 300 rows of 650 cells, 100 units a side.
struct UnkMapVec2 {
    f32 x, y;
};
inline UnkMapVec2 operator-(const UnkMapVec2& a, const UnkMapVec2& b) {
    return {a.x - b.x, a.y - b.y};
}

struct UnkMapBounds {
    UnkMapVec2 min;
    UnkMapVec2 max;

    // Empty: any cell added sets both corners.
    UnkMapBounds() { Clear(); }
    UnkMapBounds& operator=(const UnkMapBounds& other) {
        min.x = other.min.x;
        min.y = other.min.y;
        max.x = other.max.x;
        max.y = other.max.y;
        return *this;
    }
    void Clear() {
        min.x = __FLT_MAX__;
        min.y = __FLT_MAX__;
        max.x = -__FLT_MAX__;
        max.y = -__FLT_MAX__;
    }
    // Grows the area by the square of the cell at `pos`.
    void AddCell(const UnkMapVec2& pos) {
        const f32 x = pos.x;
        const f32 right = x + 100.0f;
        const f32 y = pos.y;
        const f32 top = y + 100.0f;
        min.x = min.x < x ? min.x : x;
        min.y = min.y < y ? min.y : y;
        max.x = max.x > right ? max.x : right;
        max.y = max.y > top ? max.y : top;
    }
};

inline UnkMapVec2 Min(const UnkMapVec2& a, const UnkMapVec2& b) {
    return {a.x < b.x ? a.x : b.x, a.y < b.y ? a.y : b.y};
}
inline UnkMapVec2 Max(const UnkMapVec2& a, const UnkMapVec2& b) {
    return {a.x > b.x ? a.x : b.x, a.y > b.y ? a.y : b.y};
}

struct UnkMapCell {
    UnkMapVec2 pos;
    u8 kind;           // 0x8
    f32 visitedAt;     // 0xc
    f32 revealedAt;    // 0x10
    UnkMapCell* next_row;  // 0x18
    UnkMapCell* prev_row;  // 0x20
    UnkMapCell* prev_col;  // 0x28
    UnkMapCell* next_col;  // 0x30
    bool used;         // 0x38
    u8 field_0x39;
    u8 pad_0x3a[0x7];
    bool field_0x41;
    bool field_0x42;
    u8 pad_0x43[0x5];

    UnkMapVec2 Center() const { return {pos.x + 50.0f, pos.y + 50.0f}; }
    UnkMapVec2 FarCorner() const { return {pos.x + 100.0f, pos.y + 100.0f}; }

    // Marks the cell and its eight neighbours for one of the two refreshes.
    void MarkForLinks() {
        field_0x41 = true;
        if (next_row) {
            next_row->field_0x41 = true;
            if (next_row->prev_col)
                next_row->prev_col->field_0x41 = true;
            if (next_row->next_col)
                next_row->next_col->field_0x41 = true;
        }
        if (prev_row) {
            prev_row->field_0x41 = true;
            if (prev_row->prev_col)
                prev_row->prev_col->field_0x41 = true;
            if (prev_row->next_col)
                prev_row->next_col->field_0x41 = true;
        }
        if (prev_col)
            prev_col->field_0x41 = true;
        if (next_col)
            next_col->field_0x41 = true;
        field_0x41 = true;
    }
    void MarkForRefresh() {
        field_0x42 = true;
        if (next_row) {
            next_row->field_0x42 = true;
            if (next_row->prev_col)
                next_row->prev_col->field_0x42 = true;
            if (next_row->next_col)
                next_row->next_col->field_0x42 = true;
        }
        if (prev_row) {
            prev_row->field_0x42 = true;
            if (prev_row->prev_col)
                prev_row->prev_col->field_0x42 = true;
            if (prev_row->next_col)
                prev_row->next_col->field_0x42 = true;
        }
        if (prev_col)
            prev_col->field_0x42 = true;
        if (next_col)
            next_col->field_0x42 = true;
        field_0x42 = true;
    }
};
static_assert(sizeof(UnkMapCell) == 0x48, "UnkMapCell layout");

// The cells a rectangle covers: the first and last column and row.
struct UnkMapCellRange {
    u32 firstCol, lastCol, firstRow, lastRow;
};

inline f32 ClampMapCoord(f32 v, f32 lo, f32 hi) {
    return !(v <= lo) ? (!(v >= hi) ? v : hi) : lo;
}

inline u32 ToMapCell(f32 v, f32 lo, f32 hi) {
    return static_cast<u32>(__builtin_floorf(ClampMapCoord(v * 0.01f, lo, hi)));
}

struct UnkMapShape;
struct UnkMapGrid {
    static constexpr u32 Cols = 650;
    static constexpr u32 Rows = 300;

    UnkMapCell cells[Rows * Cols];
    UnkMapVec2 origin;           // 0xd63bc0
    base::global::CStrId id;     // 0xd63bc8
    UnkMapBounds area;           // 0xd63bd0
    UnkMapBounds visitedArea;    // 0xd63be0
    UnkMapShape** field_0xd63bf0;  // shapes that block cells
    u32 field_0xd63bf8;            // their number

    // The cells that a rectangle covers, kept to the grid. Rect has min_x, min_y, max_x and max_y.
    template <class Rect>
    UnkMapCellRange CellsIn(const Rect& rect) const {
        UnkMapCellRange range;
        range.firstCol = ToMapCell(rect.min_x - origin.x + 1.0f, 0.0f, 649.0f);
        range.lastCol = ToMapCell(rect.max_x - origin.x - 1.0f, static_cast<f32>(range.firstCol), 649.0f);
        // The last row's distance comes before the first row's conversion, as the original computes them.
        const f32 firstRow = ClampMapCoord((rect.min_y - origin.y + 50.0f) * 0.01f, 0.0f, 299.0f);
        const f32 toY = rect.max_y - origin.y - 50.0f;
        range.firstRow = static_cast<u32>(__builtin_floorf(firstRow));
        range.lastRow = ToMapCell(toY, static_cast<f32>(range.firstRow), 299.0f);
        return range;
    }

    // Grows the visited area by a cell's square.
    void AddVisited(const UnkMapCell& cell) {
        const UnkMapVec2 corner = cell.FarCorner();
        const UnkMapVec2 min = Min(visitedArea.min, cell.pos);
        visitedArea.min.x = min.x;
        visitedArea.min.y = min.y;
        const UnkMapVec2 max = Max(visitedArea.max, corner);
        visitedArea.max.x = max.x;
        visitedArea.max.y = max.y;
    }
};
static_assert(__builtin_offsetof(UnkMapGrid, visitedArea) == 0xd63be0, "UnkMapGrid layout");

// The rows of the grid that a change touched. A copy takes the rows in use only.
struct UnkMapRows : base::UnkCountedArray<u32, UnkMapGrid::Rows> {
    UnkMapRows() { count = 0; }
    UnkMapRows(const UnkMapRows& other) {
        memcpy(storage, other.storage, other.count * sizeof(u32));
        count = other.count;
    }
    void Add(u32 row) { begin()[count++] = row; }
};

// Writes the texts of the given rows into the game blackboard (reflection_StoreRowTexts_le785e4.cpp).
struct UnkMinimapGrid_le785e4;
void fn_7100e785e4(UnkMinimapGrid_le785e4* self, base::UnkCountedArray<u32, 64>* rows);
inline void StoreRowTexts(UnkMapGrid* grid, UnkMapRows rows) {
    fn_7100e785e4(reinterpret_cast<UnkMinimapGrid_le785e4*>(grid),
                  reinterpret_cast<base::UnkCountedArray<u32, 64>*>(&rows));
}
