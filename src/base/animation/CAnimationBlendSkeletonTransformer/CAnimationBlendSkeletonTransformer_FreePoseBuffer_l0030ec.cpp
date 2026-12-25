// base::animation::CAnimationBlendSkeletonTransformer's unit: frees a pose buffer's six arrays, resets the
// other members, then frees each entry's two arrays and the entry array.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU9.h"
#include "types.h"

struct UnkGrowArray_l0030ec {
    s32 count;
    s32 capacity;
    void* data;

    void Free() {
        if (data) {
            count = 0;
            capacity = 0;
            fn_7100002cd0(data);
            data = nullptr;
        }
    }

    void Reset() {
        count = 0;
        capacity = 0;
        data = nullptr;
    }
};

struct UnkPoseEntry_l0030ec {
    UnkGrowArray_l0030ec array_0x0;
    UnkGrowArray_l0030ec array_0x10;
};

struct UnkPoseEntries_l0030ec {
    s32 count;
    s32 capacity;
    UnkPoseEntry_l0030ec* data;

    void Free() {
        if (data) {
            count = 0;
            capacity = 0;
            fn_7100002cd0(data);
            data = nullptr;
        }
    }
};

struct UnkPoseBuffer_l0030ec {
    UnkGrowArray_l0030ec array_0x0;
    UnkGrowArray_l0030ec array_0x10;
    UnkGrowArray_l0030ec array_0x20;
    u32 pad_0x30[2];
    u32 field_0x38;
    u32 pad_0x3c;
    u64 field_0x40;
    u64 field_0x48;
    UnkGrowArray_l0030ec array_0x50;
    UnkGrowArray_l0030ec array_0x60;
    UnkGrowArray_l0030ec array_0x70;
    u32 field_0x80;
    u32 field_0x84;
    UnkPoseEntries_l0030ec entries;  // 0x88
};

void fn_71000030ec(UnkPoseBuffer_l0030ec* self) {
    self->array_0x0.Free();
    self->array_0x10.Free();
    self->array_0x20.Free();
    self->field_0x38 = 0;
    self->field_0x40 = 0;
    self->field_0x48 = 0;
    self->array_0x50.Free();
    self->array_0x60.Free();
    self->array_0x70.Free();
    self->field_0x80 = 0;
    self->field_0x84 = 1;
    for (s32 i = 0; i < self->entries.count; i++) {
        // The first entry is emptied without freeing its arrays.
        if (i == 0) {
            auto& first = self->entries.data[0];
            first.array_0x10.Reset();
            first.array_0x0.Reset();
            self->entries.data[0].array_0x0.Free();
            self->entries.data[0].array_0x10.Free();
        } else {
            self->entries.data[i].array_0x0.Free();
            self->entries.data[i].array_0x10.Free();
        }
    }
    self->entries.Free();
}
