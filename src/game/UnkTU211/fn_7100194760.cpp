// UnkTU211: writes one entry of an output table with a 3-vector blended between three keyed vectors by
// the progress of a timed object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU208.h"
#include "types.h"

struct UnkTimed_ovb0167;

struct UnkBlendVec3 {
    f32 x;
    f32 y;
    f32 z;

    UnkBlendVec3() {}
    UnkBlendVec3(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkBlendVec3(const UnkBlendVec3& other) : x(other.x), y(other.y), z(other.z) {}
    UnkBlendVec3& operator=(const UnkBlendVec3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct UnkBlendTarget {
    u8 pad_0x0[8];
    UnkTimed_ovb0167* timed_0x8;
    u8 pad_0x10[0x10];
    UnkBlendVec3* table_0x20;
};

struct UnkBlendKeys {
    u8 pad_0x0[8];
    UnkBlendTarget* target_0x8;
    f32 end_0x10;
    f32 hold_0x14;
    UnkBlendVec3 start_0x18;
    UnkBlendVec3 middle_0x24;
    UnkBlendVec3 last_0x30;
};

static inline UnkBlendVec3 Mix(const UnkBlendVec3& from, const UnkBlendVec3& to, f32 t) {
    f32 rest = 1.0f - t;
    return UnkBlendVec3(rest * from.x + t * to.x, rest * from.y + t * to.y, rest * from.z + t * to.z);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100194760(UnkBlendKeys* self, u32 index) {
    f32 time = fn_710016cdd0(self->target_0x8->timed_0x8, index);
    UnkBlendVec3 value;
    if (time <= 0.0f) {
        value = self->start_0x18;
    } else if (time < self->end_0x10) {
        f32 t = time / self->end_0x10;
        if (t >= 1.0f)
            value = self->middle_0x24;
        else
            value = Mix(self->start_0x18, self->middle_0x24, t);
    } else if (time < self->hold_0x14) {
        value = self->middle_0x24;
    } else {
        value = self->last_0x30;
        if (time < 1.0f) {
            f32 t = (1.0f - time) / (1.0f - self->hold_0x14);
            if (t >= 1.0f)
                value = self->middle_0x24;
            else
                value = Mix(value, self->middle_0x24, t);
        }
    }
    self->target_0x8->table_0x20[index] = value;
}
