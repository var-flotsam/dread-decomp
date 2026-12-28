// Unit 2640: moves a 0x78-byte record (a word, an array of file-path records, a block of settings and a
// second array) in at an index of an engine array, moving the later records up; at the end it appends
// (fn_7101001f84).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "../UnkUnit2601/UnkUnit2601_VecCopy_b56.h"
#include "game/GUI/UnkMissionLogRecords.h"
#include "game/UnkTU2640.h"
#include "types.h"

// An array that takes the other's storage when moved and frees its own.
template <class T>
struct UnkMovableVec_l001c88 {
    UnkCopyVec_b56<T> vec;

    UnkMovableVec_l001c88(UnkMovableVec_l001c88&& other) {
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
    ~UnkMovableVec_l001c88() { vec.Free(); }
};

struct UnkValue_l001c88 {
    u32 field_0x0;
};

struct UnkRecord78_l001c88 {
    u32 field_0x0;
    UnkMovableVec_l001c88<UnkPathRecord18_b56> records;
    u64 field_0x30;
    f32 field_0x38;
    f32 field_0x3c;
    u64 field_0x40;
    u32 field_0x48;
    bool field_0x4c;
    UnkMovableVec_l001c88<UnkValue_l001c88> values;
};
static_assert(sizeof(UnkRecord78_l001c88) == 0x78);

struct UnkRecord78_b0212;
void fn_7101001f84(UnkElemArray<UnkRecord78_b0212>* self, UnkRecord78_b0212* value);

using UnkRecord78Array_l001c88 = UnkElemArray<UnkRecord78_l001c88>;

void fn_7101001c88(UnkRecord78Array_l001c88* self, UnkRecord78_l001c88* value, u32 index) {
    if (index == self->count) {
        fn_7101001f84(reinterpret_cast<UnkElemArray<UnkRecord78_b0212>*>(self),
                      reinterpret_cast<UnkRecord78_b0212*>(value));
        return;
    }
    u32 n = self->count;
    u32 capacity = self->capacity;
    if (capacity <= n && self->step != 0)
        capacity = (n / self->step + 1) * self->step;
    fn_710100147c(reinterpret_cast<UnkElemArray<UnkElem78>*>(self), capacity);
    for (u32 i = self->count - 1; i >= index; --i) {
        UnkRecord78_l001c88* q = &self->data[i];
        new (q + 1) UnkRecord78_l001c88(static_cast<UnkRecord78_l001c88&&>(*q));
        self->data[i].~UnkRecord78_l001c88();
        if (i == 0)
            break;
    }
    new (&self->data[index]) UnkRecord78_l001c88(static_cast<UnkRecord78_l001c88&&>(*value));
    ++self->count;
}
