// Unit 208: moves the listed points of a vector array by their own offsets, or by one common offset when the
// source has no array, and keeps how far each moved.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "types.h"

using base::math::CVector3D;

struct UnkPointArray_l16bf28 {
    u8 pad_0x0[0x20];
    CVector3D* data;  // 0x20
};

struct UnkOffsetSource_l16bf28 {
    u8 pad_0x0[0x10];
    CVector3D common;  // 0x10
    u8 pad_0x1c[4];
    CVector3D* data;  // 0x20
};

struct UnkOffsetApplier_l16bf28 {
    u8 pad_0x0[8];
    UnkPointArray_l16bf28* points;     // 0x8
    UnkOffsetSource_l16bf28* offsets;  // 0x10
    UnkPointArray_l16bf28* moved;      // 0x18

    void Move(u32 i, const CVector3D& offset) {
        const CVector3D& before = points->data[i];
        CVector3D after = before + offset;
        moved->data[i] = after - before;
        points->data[i] = after;
    }
};

void fn_710016bf28(UnkOffsetApplier_l16bf28* self, const u32* indices, u32 count) {
    if (self->offsets->data) {
        for (; count; --count, ++indices)
            self->Move(*indices, self->offsets->data[*indices]);
    } else {
        const CVector3D& offset = self->offsets->common;
        for (; count; --count, ++indices)
            self->Move(*indices, offset);
    }
}
