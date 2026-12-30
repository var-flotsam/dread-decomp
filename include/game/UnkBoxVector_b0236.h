#pragma once

// Unit 107 (the kd-tree builder's boxes): the box, the boxes' array and the read of a box that grows the
// array on demand.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkTU107.h"
#include "types.h"

struct UnkVec2_b0236 {
    f32 v[2];

    UnkVec2_b0236(f32 x, f32 y) {
        v[0] = x;
        v[1] = y;
    }
    UnkVec2_b0236(const UnkVec2_b0236& o) {
        v[0] = o.v[0];
        v[1] = o.v[1];
    }
    f32 operator[](u32 i) const { return v[i]; }
};

struct UnkRect_b0236 {
    f32 min_x, min_y, max_x, max_y;
    UnkRect_b0236(f32 a, f32 b, f32 c, f32 d) : min_x(a), min_y(b), max_x(c), max_y(d) {}
};

void fn_710010d61c(UnkBox_b0236* box, const UnkRect_b0236& rect);

// A 2D box and a word, copied member by member (not trivially copyable).
struct UnkBox_b0236 {
    f32 min_x;
    f32 min_y;
    f32 max_x;
    f32 max_y;
    u32 field_0x10;

    explicit UnkBox_b0236(const UnkRect_b0236& rect) { fn_710010d61c(this, rect); }
    UnkBox_b0236(const UnkBox_b0236& o)
        : min_x(o.min_x), min_y(o.min_y), max_x(o.max_x), max_y(o.max_y), field_0x10(o.field_0x10) {}
    UnkBox_b0236& operator=(const UnkBox_b0236& o) {
        min_x = o.min_x;
        min_y = o.min_y;
        max_x = o.max_x;
        max_y = o.max_y;
        field_0x10 = o.field_0x10;
        return *this;
    }
    UnkVec2_b0236 Center() const {
        const UnkVec2_b0236 sum(min_x + max_x, min_y + max_y);
        return UnkVec2_b0236(sum.v[0] * 0.5f, sum.v[1] * 0.5f);
    }
};

// The boxes' array, with the layout of base::global::CRntVector.
struct UnkBoxVector_b0236 {
    UnkBox_b0236* data;  // 0x0
    u32 count;           // 0x8
    u32 capacity;        // 0xc
    u32 step;            // 0x10
    bool grows;          // 0x14
    u32 flags;           // 0x18
    base::IAllocator* allocator;  // 0x20

    void Reserve(u32 n) {
        if (capacity < n)
            Reallocate(n);
    }
    void Reallocate(u32 new_capacity) {
        UnkBox_b0236* p = static_cast<UnkBox_b0236*>(allocator->Allocate((u64)new_capacity * sizeof(UnkBox_b0236), 8, flags));
        if (data) {
            UnkBox_b0236* src = data;
            UnkBox_b0236* dst = p;
            for (u32 i = 0; i < count; ++i, ++dst, ++src)
                new (dst) UnkBox_b0236(*src);
            allocator->Free(data);
        }
        data = p;
        capacity = new_capacity;
    }
};

// The box at `index`, growing the array to hold it when it may grow.
static inline UnkBox_b0236& BoxAt(UnkBoxVector_b0236* boxes, u32 index) {
    if (boxes->grows && boxes->count <= index) {
        if (boxes->capacity <= index && boxes->step != 0) {
            u32 grown = (index / boxes->step + 1) * boxes->step;
            if (boxes->capacity < grown)
                boxes->Reallocate(grown);
        }
        ResizeBoxVector(boxes, index + 1);
    }
    return boxes->data[index];
}
