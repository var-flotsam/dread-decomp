// Unit 2640: copies a 0x50-byte record (a word, an array of file-path records and a block of settings) in at
// an index of an engine array, moving the later records up.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "../UnkUnit2601/UnkUnit2601_VecCopy_b56.h"
#include "game/UnkRecord50Array.h"
#include "types.h"

// The file-path records, copied out of line; a move takes the other's array.
struct UnkPathRecords_lffd5e0 {
    UnkPathRecordVec_b56 vec;

    UnkPathRecords_lffd5e0(const UnkPathRecords_lffd5e0& other) { fn_7100f85f00(&vec, &other.vec); }
    UnkPathRecords_lffd5e0(UnkPathRecords_lffd5e0&& other) {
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
    ~UnkPathRecords_lffd5e0() { vec.Free(); }
};

struct UnkRecord50_lffd5e0 {
    u32 field_0x0;
    UnkPathRecords_lffd5e0 records;
    u64 field_0x30;
    f32 field_0x38;
    f32 field_0x3c;
    u64 field_0x40;
    u32 field_0x48;
    bool field_0x4c;
};
static_assert(sizeof(UnkRecord50_lffd5e0) == 0x50);

struct UnkRecord50Array_lffd5e0;  // a UnkRecord50Array

// The array's reserve, out of line (the same code as unit 2601's).
static inline void Reserve_lffd5e0(UnkRecord50Array<UnkRecord50_lffd5e0>* self, u32 n) {
    fn_7100f85d24(reinterpret_cast<UnkRecord50Vec_b56*>(self), n);
}

void fn_7100ffd5e0(UnkRecord50Array_lffd5e0* array, const UnkRecord50_lffd5e0* value, u32 index) {
    auto* self = reinterpret_cast<UnkRecord50Array<UnkRecord50_lffd5e0>*>(array);
    u32 n = self->count;
    u32 capacity = self->capacity;
    if (n == index) {
        if (capacity <= n && self->step != 0)
            capacity = (index / self->step + 1) * self->step;
        // A capacity that does not grow past the index hangs, as in the original.
        if ((s32)capacity <= (s32)index)
            for (;;) {
            }
        Reserve_lffd5e0(self, capacity);
        new (&self->data[self->count]) UnkRecord50_lffd5e0(*value);
    } else {
        if (capacity <= n && self->step != 0)
            capacity = (n / self->step + 1) * self->step;
        Reserve_lffd5e0(self, capacity);
        for (u32 i = self->count - 1; i >= index; --i) {
            UnkRecord50_lffd5e0* q = &self->data[i];
            new (q + 1) UnkRecord50_lffd5e0(static_cast<UnkRecord50_lffd5e0&&>(*q));
            self->data[i].~UnkRecord50_lffd5e0();
            if (i == 0)
                break;
        }
        new (&self->data[index]) UnkRecord50_lffd5e0(*value);
    }
    ++self->count;
}
