// Unit 2506: appends a group of refcounted handles and one refcounted handle to the paired arrays of the
// group container, growing it first when full, and returns the new group. Names and layouts are placeholders.
#include "game/UnkGroupArray_ovb0244.h"
#include "types.h"

#pragma pack(push, 4)
struct UnkHandleGroup_ld4b8f4 {
    u32 count;
    UnkRefCountedU_ovb0244* items[128];
};
#pragma pack(pop)

struct UnkHandleGroupArray_ld4b8f4 {
    UnkHandleGroup_ld4b8f4* groups;
    UnkRefCountedU_ovb0244** handles;
    u32 count;
    u32 capacity;
    u32 step;
};

void fn_7100d4ae50(UnkHandleGroupArray_ld4b8f4* self, u32 capacity);

static inline void Release(UnkRefCountedU_ovb0244* h) {
    if (h) {
        if (--h->ref_count == 0)
            h->Delete();
    }
}

UnkHandleGroup_ld4b8f4* fn_7100d4b8f4(UnkHandleGroupArray_ld4b8f4* self, UnkRefCountedU_ovb0244** handle,
                                      UnkHandleGroup_ld4b8f4* source) {
    u32 index = self->count;
    if (index == self->capacity) {
        fn_7100d4ae50(self, index + self->step);
        index = self->count;
    }
    UnkRefCountedU_ovb0244** slots = self->handles;
    slots[index] = nullptr;
    if (UnkRefCountedU_ovb0244* h = *handle) {
        ++h->ref_count;
        Release(slots[index]);
        slots[index] = h;
    }
    UnkHandleGroup_ld4b8f4* groups = self->groups;
    u64 n = self->count;
    u32 copied = source->count;
    for (u64 i = 0; i < copied; ++i) {
        groups[n].items[i] = nullptr;
        if (UnkRefCountedU_ovb0244* h = source->items[i]) {
            ++h->ref_count;
            Release(groups[n].items[i]);
            groups[n].items[i] = h;
        }
        copied = source->count;
    }
    groups[n].count = copied;
    u32 new_count = self->count + 1;
    self->count = new_count;
    UnkHandleGroup_ld4b8f4* base = self->groups;
    UnkHandleGroup_ld4b8f4* end = &base[new_count];
    return new_count != 0 ? end - 1 : base;
}
