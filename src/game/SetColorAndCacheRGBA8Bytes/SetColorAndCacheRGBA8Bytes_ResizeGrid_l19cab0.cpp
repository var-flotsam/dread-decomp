// Unit 224 (tools/tu_map.py): sets a quad grid's size and, when it outgrows what was built before, regrows
// its per-cell vectors, its vertex array and its index array and rebuilds the vertex and index buffers.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkTU174.h"
#include "game/UnkTU182.h"
#include "game/UnkTU224.h"
#include "game/UnkTU83.h"
#include "types.h"

extern "C" [[noreturn]] void __assert_fail(const char* expr, const char* file, int line, const char* func);

// base::global::CRntVector (the engine's growable array, base/global/CRntVector.h's layout) with its
// bounds-checked element access and its resize.
template <class T>
struct UnkFrameVector : base::global::CRntVector<T> {
    const T& operator[](u32 i) const {
        if (!(i < this->count))
            __assert_fail("i < m_iSize", "..\\Base/global/RntVector.h", 0x15b, "operator[]");
        return this->data[i];
    }

    // Grows to `n` value-initialised elements or drops the ones past `n`. Trivially copyable
    // elements are moved with memcpy and cleared with memset, others one by one.
    void Resize(u32 n) {
        if (this->count < n) {
            if constexpr (__is_trivially_copyable(T)) {
                T* p;
                if (this->capacity < n) {
                    p = static_cast<T*>(this->allocator->Allocate((u64)n * sizeof(T), 8, this->flags));
                    if (this->data) {
                        __builtin_memcpy(p, this->data, (u64)this->count * sizeof(T));
                        this->allocator->Free(this->data);
                    }
                    this->data = p;
                    this->capacity = n;
                } else {
                    p = this->data;
                }
                __builtin_memset(&p[this->count], 0, (u64)(n - this->count) * sizeof(T));
            } else {
                if (this->capacity < n) {
                    T* p = static_cast<T*>(this->allocator->Allocate((u64)n * sizeof(T), 8, this->flags));
                    if (this->data) {
                        T* src = this->data;
                        T* dst = p;
                        for (u32 i = 0; i < this->count; ++i, ++dst, ++src)
                            new (dst) T(*src);
                        this->allocator->Free(this->data);
                    }
                    this->data = p;
                    this->capacity = n;
                }
                for (u32 i = this->count; i < n; ++i)
                    new (&this->data[i]) T();
            }
            this->count = n;
        } else if (n < this->count) {
            this->count = n;
        }
    }
};

// A per-frame pair of floats.
struct UnkFramePair {
    f32 x, y;

    UnkFramePair() : x(0.0f), y(0.0f) {}
    UnkFramePair(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkFramePair(const UnkFramePair& other) {
        x = other.x;
        y = other.y;
    }
};

struct UnkQuadGrid_l19d174;
void fn_710019d174(UnkQuadGrid_l19d174* self, bool with_attributes);

struct UnkQuadGrid_l19cab0 {
    u8 pad_0x0[0x20];
    u32 columns;      // 0x20
    u32 rows;         // 0x24
    u32 max_columns;  // 0x28, the most built so far
    u32 max_rows;     // 0x2c
    u8 pad_0x30[0x18];
    UnkFramePair cell_size;  // 0x48
    u8 pad_0x50[0x30];
    void* vertices;  // 0x80
    f32* positions;  // 0x88, two per vertex
    f32* uvs;        // 0x90, two per vertex
    f32* colors;     // 0x98, four per vertex
    UnkFrameVector<UnkFramePair> sizes;    // 0xa0
    UnkFrameVector<UnkFramePair> offsets;  // 0xc8
    UnkFrameVector<f32> advances;          // 0xf0
    UnkObj_7100161b90* vertex_buffer;      // 0x118
    u8 pad_0x120[0x10];
    UnkObj_71001541a0* index_buffer;  // 0x130
    u8 pad_0x138[0x75];
    bool dirty;  // 0x1ad

    // Creates both buffers anew, unless one of them would be empty.
    void CreateBuffers(u32 index_size, u32 vertex_size, u16* indices) {
        if (index_size == 0 || vertex_size == 0)
            return;
        if (index_buffer)
            fn_71001541a0(index_buffer);
        alignas(8) u32 index_count = 1;
        fn_7100154020(&index_buffer, index_size, &index_count, indices, 1, 2);
        if (vertex_buffer)
            fn_7100161b90(vertex_buffer);
        alignas(8) u32 vertex_count = 1;
        fn_7100161960(&vertex_buffer, vertex_size, nullptr, &vertex_count);
    }
};
static_assert(__builtin_offsetof(UnkQuadGrid_l19cab0, sizes) == 0xa0, "UnkQuadGrid_l19cab0 layout");
static_assert(__builtin_offsetof(UnkQuadGrid_l19cab0, index_buffer) == 0x130, "UnkQuadGrid_l19cab0 layout");
static_assert(__builtin_offsetof(UnkQuadGrid_l19cab0, dirty) == 0x1ad, "UnkQuadGrid_l19cab0 layout");

struct UnkScreenObject_710019c9f4;

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710019cab0(UnkScreenObject_710019c9f4* screen, u32 columns, u32 rows) {
    UnkQuadGrid_l19cab0* self = reinterpret_cast<UnkQuadGrid_l19cab0*>(screen);
    self->dirty = true;
    self->columns = columns;
    self->rows = rows;
    if (self->max_columns >= columns && self->max_rows >= rows)
        return;
    self->max_columns = self->max_columns > columns ? self->max_columns : columns;
    self->max_rows = self->max_rows > rows ? self->max_rows : rows;

    UnkFramePair cell_size;
    cell_size = self->cell_size;
    u32 cells = rows * columns;
    self->sizes.Resize(cells);
    self->offsets.Resize(cells);
    self->advances.Resize(cells);
    for (u32 i = 0; i < cells; ++i) {
        *fn_710019cf9c(&self->sizes, i) = cell_size;
        *fn_710019cf9c(&self->offsets, i) = UnkFramePair();
        *fn_71000d4a50(&self->advances, i) = 0.0f;
    }

    // Four vertices per cell, each with a position, texture coordinates and a colour.
    u32 floats = cells * 32;
    GetDefaultAllocator()->Free(self->vertices);
    f32* vertices = static_cast<f32*>(GetDefaultAllocator()->Allocate(floats * sizeof(f32), 8, 0xc));
    self->vertices = vertices;
    self->positions = vertices;
    self->uvs = vertices + cells * 8;
    self->colors = vertices + cells * 16;
    fn_710019d174(reinterpret_cast<UnkQuadGrid_l19d174*>(self), true);

    // Two triangles per cell.
    u32 index_count = cells * 6;
    u16* indices = static_cast<u16*>(GetDefaultAllocator()->Allocate(index_count * sizeof(u16), 8, 0xc));
    for (u32 column = 0; column < self->columns; ++column) {
        for (u32 row = 0; row < self->rows; ++row) {
            u32 cell = self->rows * column + row;
            u32 v = cell * 4;
            u32 next = v + 1;
            u16* t = &indices[cell * 6];
            t[0] = v;
            t[1] = t[4] = next + 1;
            t[2] = t[3] = next;
            t[5] = v + 3;
        }
    }
    self->CreateBuffers(index_count * sizeof(u16), floats * sizeof(f32), indices);
    GetDefaultAllocator()->Free(indices);
}
