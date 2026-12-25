// UnkTU2566 (the minimap's unit): repaints the minimap texture's pixels of the listed grid cells, coloured by
// kind or by how recently they were visited, and hands the texture and the changed rectangle to the render
// passes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2566.h"
#include "types.h"

// The frame timer's current time.
struct UnkFrameClock_le951d4 {
    u8 pad_0x0[0x2c];
    f32 time;
};

struct UnkLinkedCell_e;
void RecomputeLinkedCellNeighbourMask(UnkLinkedCell_e* self);
void fn_7100e78060(UnkLinkedCell_e* self);

// A grid cell: its place, kind, when it was visited and revealed, and its neighbour flags.
struct UnkMinimapCell_le951d4 {
    f32 x;
    f32 y;
    u8 kind;
    u8 pad_0x9[3];
    f32 visited_at;
    f32 revealed_at;
    u8 pad_0x14[0x2b];
    u8 field_0x3f;
    u8 field_0x40;
    bool dirty;
    bool field_0x42;

    u8 Links() {
        if (dirty)
            RecomputeLinkedCellNeighbourMask(reinterpret_cast<UnkLinkedCell_e*>(this));
        return field_0x3f;
    }
    void Refresh() {
        if (field_0x42)
            fn_7100e78060(reinterpret_cast<UnkLinkedCell_e*>(this));
    }
};
static_assert(__builtin_offsetof(UnkMinimapCell_le951d4, field_0x3f) == 0x3f, "layout");

struct UnkMinimapOrigin_le951d4 {
    u8 pad_0x0[0x68];
    f32 x;
    f32 y;
};

// This function's own view of the owner.
struct UnkMinimapOwner_le951d4 {
    u8 pad_0x0[0x68];
    UnkMinimapOrigin_le951d4* map;
    u8 pad_0x70[0xa8];
    u8 grid[1];  // 0x118
};

struct UnkGridCell_e;
UnkGridCell_e* fn_7100e796a8(void* grid, u32 index);

extern u32 g_unk_7101aa9e38[][1024];

static inline f32 Clamp(f32 value, f32 low, f32 high) {
    return value <= low ? low : (value >= high ? high : value);
}

void fn_7100e951d4(UnkMinimapOwner* owner, u32 count, void* items, bool by_kind) {
    auto* self = reinterpret_cast<UnkMinimapOwner_le951d4*>(owner);
    if (count == 0)
        return;
    const u32* indices = static_cast<const u32*>(items);
    const f32 now = reinterpret_cast<const UnkFrameClock_le951d4*>(g_unk_7101d47328)->time;
    const f32 cell_size = g_unk_710164be30 + g_unk_710164be30;
    u32 min_x = 0xffffffff;
    u32 min_y = 0xffffffff;
    u32 max_x = 0;
    u32 max_y = 0;
    for (u32 i = 0; i < count; ++i) {
        auto* cell = reinterpret_cast<UnkMinimapCell_le951d4*>(fn_7100e796a8(self->grid, indices[i]));
        if (!cell)
            continue;
        f32 red;
        f32 green;
        if (by_kind) {
            red = cell->kind > 1 ? 1.0f : 0.0f;
            green = cell->kind == 6 ? 1.0f : 0.0f;
        } else {
            red = Clamp(now - cell->visited_at, 0.0f, 1.0f);
            f32 revealed = 0.0f;
            if (cell->kind == 6 && !(now - cell->revealed_at <= 0.0f))
                revealed = now - cell->revealed_at >= 1.0f ? 1.0f : now - cell->revealed_at;
            green = revealed + red * 0.4f * (1.0f - revealed);
        }
        const f32 r = Clamp(red * 255.0f, 0.0f, 255.0f);
        const f32 g = Clamp(green * 255.0f, 0.0f, 255.0f);
        const u8 links = cell->Links();
        const u8 red_byte = (u8)r;
        const u8 green_byte = (u8)g;
        cell->Refresh();
        const f32 cx = (cell->x - self->map->x) / cell_size;
        u32 x = (u32)cx;
        const f32 cy = (cell->y - self->map->y) / cell_size;
        u32 y = (u32)cy;
        if (x >= 0x3ff)
            x = 0x3ff;
        if (y >= 0x1ff)
            y = 0x1ff;
        u32* pixel = &g_unk_7101aa9e38[y][x];
        u32 color = (u32)red_byte | (u32)green_byte << 8;
        color |= (u32)links << 16;
        color |= (u32)cell->field_0x40 << 24;
        if (*pixel == color)
            continue;
        *pixel = color;
        min_x = x < min_x ? x : min_x;
        min_y = y < min_y ? y : min_y;
        max_x = x > max_x ? x : max_x;
        max_y = y > max_y ? y : max_y;
    }
    if (min_y <= max_y && min_x <= max_x) {
        fn_7100219294(g_unk_7101d47300, 0x6fc641f145352069, reinterpret_cast<const f32*>(g_unk_7101aa9e38), 6);
        u32 rect[4] = {min_x, min_y, max_x, max_y};
        fn_7100219294(g_unk_7101d47300, 0x7bc15ce967f525d2, reinterpret_cast<const f32*>(rect), 6);
    }
}
