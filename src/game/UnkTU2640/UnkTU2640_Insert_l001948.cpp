// Unit 2640: inserts a copy of a 0x78-byte record (a word, an array of file-path records, a block of
// settings and an array of 8-byte values) at an index of an engine array, moving the later records up; at
// the end it appends (fn_7101001694).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "../UnkUnit2601/UnkUnit2601_VecCopy_b56.h"
#include "game/GUI/UnkMissionLogRecords.h"
#include "game/UnkTU2640.h"
#include "types.h"

// The file-path records: copied through unit 2601's copy, moved by taking the other's array.
struct UnkPathRecords_l001948 {
    UnkPathRecordVec_b56 vec;

    UnkPathRecords_l001948(const UnkPathRecords_l001948& other) { fn_7100f85f00(&vec, &other.vec); }
    UnkPathRecords_l001948(UnkPathRecords_l001948&& other) {
        vec.data = other.vec.data;
        vec.count = other.vec.count;
        vec.capacity = other.vec.capacity;
        vec.step = other.vec.step;
        vec.field_0x14 = other.vec.field_0x14;
        vec.flags = other.vec.flags;
        vec.allocator = other.vec.allocator;
        other.vec.data = nullptr;
        other.vec.count = 0;
        other.vec.capacity = 0;
    }
    ~UnkPathRecords_l001948() { vec.Free(); }
};

// An array of 8-byte values, copied bitwise.
struct UnkValueArray_l001948 {
    u64* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    UnkValueArray_l001948(const UnkValueArray_l001948& other)
        : data(nullptr), count(0), capacity(0), step(other.step), field_0x14(other.field_0x14),
          flags(other.flags), allocator(other.allocator) {
        u32 new_capacity = other.capacity;
        if (capacity < new_capacity) {
            u64* p = static_cast<u64*>(allocator->Allocate((u64)new_capacity * sizeof(u64), 8, flags));
            if (data) {
                __builtin_memcpy(p, data, (u64)count * sizeof(u64));
                allocator->Free(data);
            }
            data = p;
            capacity = new_capacity;
        }
        __builtin_memcpy(data, other.data, (u64)other.count * sizeof(u64));
        count = other.count;
    }
    UnkValueArray_l001948(UnkValueArray_l001948&& other)
        : data(other.data), count(other.count), capacity(other.capacity), step(other.step),
          field_0x14(other.field_0x14), flags(other.flags), allocator(other.allocator) {
        other.data = nullptr;
        other.count = 0;
        other.capacity = 0;
    }
    ~UnkValueArray_l001948() {
        if (data) {
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};

struct UnkRecord78_l001948 {
    u32 field_0x0;
    UnkPathRecords_l001948 records;
    u64 field_0x30;
    f32 field_0x38;
    f32 field_0x3c;
    u64 field_0x40;
    u32 field_0x48;
    bool field_0x4c;
    UnkValueArray_l001948 values;
};
static_assert(sizeof(UnkRecord78_l001948) == 0x78);

using UnkRecord78Array_l001948 = UnkElemArray<UnkRecord78_l001948>;

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7101001948(UnkRecord78Array_l001948* self, const UnkRecord78_l001948* value, u32 index) {
    if (index == self->count) {
        fn_7101001694(reinterpret_cast<UnkElemArray<UnkElem78>*>(self), reinterpret_cast<const UnkElem78*>(value));
        return;
    }
    u32 n = self->count;
    u32 capacity = self->capacity;
    if (capacity <= n && self->step != 0)
        capacity = (n / self->step + 1) * self->step;
    fn_710100147c(reinterpret_cast<UnkElemArray<UnkElem78>*>(self), capacity);
    for (u32 i = self->count - 1; i >= index; --i) {
        UnkRecord78_l001948* q = &self->data[i];
        new (q + 1) UnkRecord78_l001948(static_cast<UnkRecord78_l001948&&>(*q));
        self->data[i].~UnkRecord78_l001948();
        if (i == 0)
            break;
    }
    new (&self->data[index]) UnkRecord78_l001948(*value);
    ++self->count;
}
