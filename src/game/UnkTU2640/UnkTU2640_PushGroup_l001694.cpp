// Unit 2640: appends a copy of a group (a record with a path-record array and a packed tail, plus an array of u64
// ids) to an array of 0x78-byte groups after reserving room.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include "base/global/CRntVector.h"
#include "game/GUI/UnkMissionLogRecords.h"
#include "game/UnkElem78.h"
#include "game/UnkTU2640.h"
#include "types.h"
#include "../UnkUnit2601/UnkUnit2601_VecCopy_b56.h"

struct __attribute__((packed)) UnkTU2640GroupTail {
    u64 field_0x0;
    u64 field_0x8;
    u64 field_0x10;
    u32 field_0x18;
    bool field_0x1c;
};

struct UnkTU2640IdList {
    u64* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    UnkTU2640IdList(const UnkTU2640IdList& o) {
        data = nullptr;
        count = 0;
        capacity = 0;
        step = o.step;
        field_0x14 = o.field_0x14;
        flags = o.flags;
        allocator = o.allocator;
        u32 cap = o.capacity;
        u64* p = nullptr;
        if (cap) {
            p = static_cast<u64*>(allocator->Allocate((u64)cap * 8, 8, flags));
            if (data) {
                __builtin_memcpy(p, data, (u64)count * 8);
                allocator->Free(data);
            }
            data = p;
            capacity = cap;
        }
        __builtin_memcpy(p, o.data, (u64)o.count * 8);
        count = o.count;
    }
};

struct UnkTU2640PushedGroup {
    u32 field_0x0;
    UnkPathRecordsVec_b56 paths;  // 0x8
    UnkTU2640GroupTail tail;      // 0x30
    UnkTU2640IdList ids;          // 0x50

    UnkTU2640PushedGroup(const UnkTU2640PushedGroup& o) : field_0x0(o.field_0x0), paths(o.paths), tail(o.tail), ids(o.ids) {}
};
static_assert(sizeof(UnkTU2640PushedGroup) == 0x78, "UnkTU2640PushedGroup layout");

void fn_7101001694(UnkElemArray<UnkElem78>* self, const UnkElem78* value) {
    u32 n = self->count;
    u32 cap = self->capacity;
    if (cap <= n && self->step != 0)
        cap = (n / self->step + 1) * self->step;
    if ((s32)n >= (s32)cap)
        for (;;) {
        }
    fn_710100147c(self, cap);
    new (&reinterpret_cast<UnkTU2640PushedGroup*>(self->data)[self->count])
        UnkTU2640PushedGroup(*reinterpret_cast<const UnkTU2640PushedGroup*>(value));
    self->count = self->count + 1;
}
