#pragma once

// Unit 107 (the kd-tree builder's boxes): the box, the boxes' array and the read of a box that grows the
// array on demand.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkTU107.h"
#include "types.h"

typedef u32 a_u32_b0236;

// A 2D box and a word, copied word by word through an aliasing type (not trivially copyable).
struct UnkBox_b0236 {
    u32 words[5];

    UnkBox_b0236(const UnkBox_b0236& o) {
        for (u32 i = 0; i < 5; ++i)
            reinterpret_cast<a_u32_b0236*>(words)[i] = reinterpret_cast<const a_u32_b0236*>(o.words)[i];
    }
    f32 Float(u32 i) const { return reinterpret_cast<const f32*>(words)[i]; }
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
