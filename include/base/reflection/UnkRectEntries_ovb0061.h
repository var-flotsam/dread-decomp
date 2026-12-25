#pragma once

// Unit 281 ("base::reflection"): the rectangle entries of the owner src/base/reflection/reflection_rects_ovb0061.cpp
// constructs (0x28 bytes each, in a growable array at the owner's +8), and the pointer arrays beside them. The
// arrays have base/global/CRntVector.h's layout.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "types.h"

extern "C" [[noreturn]] void __assert_fail(const char* expr, const char* file, int line, const char* func);

struct UnkRect_ovb0061 {
    u32 x;
    u32 y;
    u32 w;
    u32 h;

    bool IsSet() const { return w || h || x || y; }
};

// A rectangle with two factors (0 and 1 by default); copied member by member.
struct UnkRectValue_ovb0061 {
    UnkRect_ovb0061 rect;
    f32 field_0x10;
    f32 field_0x14;

    UnkRectValue_ovb0061() : rect{0, 0, 0, 0}, field_0x10(0.0f), field_0x14(1.0f) {}
    UnkRectValue_ovb0061(const UnkRectValue_ovb0061& o)
        : rect{o.rect.x, o.rect.y, o.rect.w, o.rect.h}, field_0x10(o.field_0x10), field_0x14(o.field_0x14) {}
    UnkRectValue_ovb0061& operator=(const UnkRectValue_ovb0061&) = default;
};

struct UnkRectEntry_ovb0061 {
    void* owner;
    UnkRectValue_ovb0061 value;  // +0x8
    u8 selected;                 // +0x20

    UnkRectEntry_ovb0061() : owner(nullptr), selected(0) {}
    UnkRectEntry_ovb0061(const UnkRectEntry_ovb0061& o) : owner(o.owner), value(o.value) {
        selected = o.selected;
    }
};
static_assert(sizeof(UnkRectEntry_ovb0061) == 0x28, "UnkRectEntry_ovb0061 layout");

struct UnkRectEntries_ovb0061 {
    UnkRectEntry_ovb0061* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool growable;
    u32 flags;
    base::IAllocator* allocator;

    UnkRectEntry_ovb0061& operator[](u32 i) {
        if (!(i < count))
            __assert_fail("i < m_iSize", "..\\Base/global/RntVector.h", 0x15b, "operator[]");
        return data[i];
    }

    void Reallocate(u32 new_capacity) {
        UnkRectEntry_ovb0061* p = static_cast<UnkRectEntry_ovb0061*>(
            allocator->Allocate((u64)new_capacity * sizeof(UnkRectEntry_ovb0061), 8, flags));
        if (data) {
            UnkRectEntry_ovb0061* src = data;
            UnkRectEntry_ovb0061* dst = p;
            for (u32 i = 0; i < count; ++i, ++dst, ++src)
                new (dst) UnkRectEntry_ovb0061(*src);
            allocator->Free(data);
        }
        data = p;
        capacity = new_capacity;
    }
};

// A pointer array, made with its growth step and flags.
struct UnkRectPtrArray_ovb0061 {
    void** data;
    u32 count;
    u32 capacity;
    u32 step;
    bool growable;
    u32 flags;
    base::IAllocator* allocator;

    UnkRectPtrArray_ovb0061(u32 step_, u32 flags_)
        : data(nullptr), count(0), capacity(0), step(step_), growable(true), flags(flags_),
          allocator(GetDefaultAllocator()) {}
    UnkRectPtrArray_ovb0061(const UnkRectPtrArray_ovb0061& o)
        : data(nullptr), count(0), capacity(0), step(o.step), growable(o.growable), flags(o.flags),
          allocator(o.allocator) {
        if (u32 n = o.capacity)
            Reallocate(n);
        __builtin_memcpy(data, o.data, (u64)o.count * sizeof(void*));
        count = o.count;
    }

    void Reallocate(u32 n) {
        void** p = static_cast<void**>(allocator->Allocate((u64)n * sizeof(void*), 8, flags));
        if (data) {
            __builtin_memcpy(p, data, (u64)count * sizeof(void*));
            allocator->Free(data);
        }
        data = p;
        capacity = n;
    }

    void Reserve(u32 n) {
        if (capacity < n)
            Reallocate(n);
    }
};
