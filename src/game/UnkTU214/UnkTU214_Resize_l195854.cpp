// UnkTU214 (tools/tu_map.py unit 214): resizes a grid of quads: reallocates the column widths, row
// heights and vertex arrays, lays the quads out and rebuilds the index and vertex buffers.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkTU174.h"
#include "game/UnkTU182.h"
#include "game/UnkTU53.h"
#include "types.h"

// The value fn_7100154020 takes by pointer: one u32 that starts at zero. The default one is a
// function-local static (g_unk_716e34c2a0, guard g_unk_716e34c2a8).
struct UnkCount_710016e75c {
    u32 field_0x0;  // 0x0

    UnkCount_710016e75c() { field_0x0 = 0; }

    static UnkCount_710016e75c GetDefault() {
        static UnkCount_710016e75c s_default;
        return s_default;
    }
};

struct UnkQuadGrid_l195854 {
    u8 pad_0x0[0x20];
    u32 cols;                    // 0x20
    u32 rows;                    // 0x24
    u32 capCols;                 // 0x28
    u32 capRows;                 // 0x2c
    u8 pad_0x30[0x18];
    f32 defaultWidth;            // 0x48
    f32 defaultHeight;           // 0x4c
    f32 uvOrigin[2];             // 0x50
    f32 uvSize[2];               // 0x58
    f32 color[4];                // 0x60
    f32* vertexData;             // 0x70
    f32* positions;              // 0x78
    f32* uvs;                    // 0x80
    f32* colors;                 // 0x88
    f32* widths;                 // 0x90
    f32* heights;                // 0x98
    UnkObj_7100161b90* positionBuffer;  // 0xa0
    UnkObj_7100161b90* uvBuffer;        // 0xa8
    u8 pad_0xb0[0x8];
    UnkObj_71001541a0* indexBuffer;     // 0xb8
    u8 pad_0xc0[0x8];
    u32 field_0xc8;              // 0xc8
    u32 field_0xcc;              // 0xcc
    u8 pad_0xd0[0x65];
    bool dirty;                  // 0x135

    void SetCorner(u32 col, u32 row, u32 corner, f32 x, f32 y, bool right, bool bottom) {
        u32 v = (col * rows + row) * 4 + corner;
        f32* pos = &positions[v * 2];
        f32* uv = &uvs[v * 2];
        f32* c = &colors[v * 4];
        pos[0] = x;
        pos[1] = y;
        pos[0] = fn_71000768c0(pos[0]);
        pos[1] = fn_71000768f0(pos[1]);
        uv[0] = right ? uvOrigin[0] + uvSize[0] : uvOrigin[0];
        uv[1] = bottom ? uvOrigin[1] + uvSize[1] : uvOrigin[1];
        c[0] = color[0];
        c[1] = color[1];
        c[2] = color[2];
        c[3] = color[3];
    }
};
static_assert(__builtin_offsetof(UnkQuadGrid_l195854, indexBuffer) == 0xb8, "UnkQuadGrid_l195854 layout");
static_assert(__builtin_offsetof(UnkQuadGrid_l195854, dirty) == 0x135, "UnkQuadGrid_l195854 layout");

void fn_7100195854(UnkQuadGrid_l195854* self, u32 cols, u32 rows) {
    if (self->cols == cols && self->rows == rows)
        return;
    self->dirty = true;
    self->cols = cols;
    self->rows = rows;
    self->field_0xc8 = cols;
    self->field_0xcc = rows;
    if (self->capCols >= cols && self->capRows >= rows)
        return;
    self->capCols = self->capCols > cols ? self->capCols : cols;
    self->capRows = self->capRows > rows ? self->capRows : rows;

    GetDefaultAllocator()->Free(self->widths);
    self->widths = static_cast<f32*>(GetDefaultAllocator()->Allocate(self->cols * sizeof(f32), 8, 0xc));
    for (u32 i = 0; i < self->cols; ++i)
        self->widths[i] = self->defaultWidth;

    GetDefaultAllocator()->Free(self->heights);
    self->heights = static_cast<f32*>(GetDefaultAllocator()->Allocate(self->rows * sizeof(f32), 8, 0xc));
    for (u32 i = 0; i < self->rows; ++i)
        self->heights[i] = self->defaultHeight;

    // Four corners per quad: two position floats, two uv floats and four colour floats each.
    u32 quadCount = self->cols * self->rows;
    u32 floatCount = quadCount * 32;
    GetDefaultAllocator()->Free(self->vertexData);
    f32* data = static_cast<f32*>(GetDefaultAllocator()->Allocate(floatCount * sizeof(f32), 8, 0xc));
    self->uvs = data + quadCount * 8;
    self->colors = data + quadCount * 16;
    self->vertexData = data;
    self->positions = data;

    f32 x = 0.0f;
    for (u32 i = 0; i < self->cols; ++i) {
        f32 right = x + self->widths[i];
        f32 y = 0.0f;
        for (u32 j = 0; j < self->rows; ++j) {
            f32 bottom = y - self->heights[j];
            for (u32 corner = 0; corner < 4; ++corner) {
                bool is_right = (corner & 1) != 0;
                bool is_bottom = (corner & 2) != 0;
                self->SetCorner(i, j, corner, is_right ? right : x, is_bottom ? bottom : y, is_right, is_bottom);
            }
            y = bottom;
        }
        x = right;
    }

    // Two triangles per quad.
    u32 indexCount = quadCount * 6;
    u16* indices = static_cast<u16*>(GetDefaultAllocator()->Allocate(indexCount * sizeof(u16), 8, 0xc));
    for (u32 i = 0; i < self->cols; ++i) {
        for (u32 j = 0; j < self->rows; ++j) {
            u32 q = i * self->rows + j;
            u16 corner = q * 4;
            u16* idx = &indices[q * 6];
            idx[0] = corner++;
            idx[2] = idx[3] = corner++;
            idx[1] = idx[4] = corner++;
            idx[5] = corner;
        }
    }

    u32 indexSize = indexCount * sizeof(u16);
    u32 vertexSize = floatCount * sizeof(f32);
    if (indexSize != 0 && vertexSize != 0) {
        if (self->indexBuffer)
            fn_71001541a0(self->indexBuffer);
        UnkCount_710016e75c count = UnkCount_710016e75c::GetDefault();
        fn_7100154020(&self->indexBuffer, indexSize, &count.field_0x0, indices, 1, 2);
        if (self->positionBuffer)
            fn_7100161b90(self->positionBuffer);
        alignas(8) u32 positionCount = 1;
        fn_7100161960(&self->positionBuffer, vertexSize, nullptr, &positionCount);
        if (self->uvBuffer)
            fn_7100161b90(self->uvBuffer);
        alignas(8) u32 uvCount = 1;
        fn_7100161960(&self->uvBuffer, vertexSize, nullptr, &uvCount);
    }
    GetDefaultAllocator()->Free(indices);
}
