// Unit 2506: erases one group (and its handle) from a group array, moving the last group and handle into
// its place; returns the group now at the erased position.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGroupArray_ovb0244.h"
#include "game/UnkTU2506.h"
#include "types.h"

void fn_7100d48e50(UnkSlotGroup_ovb0244* self);

// Takes over the records of another group.
static inline void CopyGroup(UnkSlotGroup_ovb0244& dst, UnkSlotGroup_ovb0244& src) {
    for (u64 j = 0; j < src.count; ++j)
        fn_7100d4b2fc(reinterpret_cast<char*>(&dst.items[j]), reinterpret_cast<char*>(&src.items[j]));
    dst.count = src.count;
}

static inline void Release(UnkRefCountedU_ovb0244* h) {
    if (h) {
        if (--h->ref_count == 0)
            h->Delete();
    }
}

UnkSlotGroup_ovb0244* fn_7100d47434(UnkGroupArray_ovb0244* self, UnkSlotGroup_ovb0244* group) {
    u32 index = group - self->groups;
    fn_7100d48e50(&self->groups[index]);
    Release(self->handles[index]);
    u32 last = self->count - 1;
    if (last != index) {
        CopyGroup(self->groups[index], self->groups[last]);
        fn_7100d48e50(&self->groups[self->count - 1]);

        UnkRefCountedU_ovb0244** handles = self->handles;
        u32 moved = self->count - 1;
        handles[index] = nullptr;
        if (UnkRefCountedU_ovb0244* h = handles[moved]) {
            ++h->ref_count;
            Release(handles[index]);
            handles[index] = h;
        }
        Release(self->handles[self->count - 1]);
    }
    --self->count;
    return &self->groups[index];
}
