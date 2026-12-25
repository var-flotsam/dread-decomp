// Unit 2506: appends a group of refcounted handles and one refcounted handle to the paired arrays of the
// group container, growing it first when full, and returns the new group.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "game/UnkGroupArray_ovb0244.h"
#include "game/UnkTU2506.h"
#include "types.h"

struct UnkHandleRef_ld4ae50 {
    UnkRefCountedU_ovb0244* object;
};

#pragma pack(push, 4)
struct UnkHandleGroup_ld4ae50 {
    u32 count;
    UnkHandleRef_ld4ae50 items[128];
};
#pragma pack(pop)


static inline void Release(UnkRefCountedU_ovb0244* h) {
    if (h) {
        if (--h->ref_count == 0)
            h->Delete();
    }
}

static inline void CopyHandle(UnkHandleRef_ld4ae50* dst, const UnkHandleRef_ld4ae50& src) {
    *dst = UnkHandleRef_ld4ae50();
    if (UnkRefCountedU_ovb0244* h = src.object) {
        ++h->ref_count;
        Release(dst->object);
        dst->object = h;
    }
}

UnkHandleGroup_ld4ae50* fn_7100d4b8f4(UnkHandleGroupArray_ld4ae50* self, UnkRefCountedU_ovb0244** handle,
                                      UnkHandleGroup_ld4ae50* source) {
    u32 index = self->count;
    if (index == self->capacity) {
        fn_7100d4ae50(self, index + self->step);
        index = self->count;
    }
    UnkRefCountedU_ovb0244** slots = self->keys;
    slots[index] = nullptr;
    if (UnkRefCountedU_ovb0244* h = *handle) {
        ++h->ref_count;
        Release(slots[index]);
        slots[index] = h;
    }
    UnkHandleGroup_ld4ae50* groups = self->values;
    u64 n = self->count;
    u32 copied = 0;
    if (source->count != 0) {
        u64 i = 0;
        do {
            CopyHandle(&groups[n].items[i], source->items[i]);
            copied = source->count;
            ++i;
        } while (i < copied);
    }
    groups[n].count = copied;
    u32 new_count = self->count + 1;
    self->count = new_count;
    UnkHandleGroup_ld4ae50* base = self->values;
    UnkHandleGroup_ld4ae50* end = &base[new_count];
    return new_count != 0 ? end - 1 : base;
}
