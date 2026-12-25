// Engine unit 259 (graphics): binds the four view matrices and an object's two vectors as uniforms of
// the current program, for each shader stage that has them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/UnkTU180.h"
#include "game/UnkTU181.h"
#include "game/UnkTU230.h"
#include "types.h"

struct UnkGfx_l1d3320 {
    u8 pad_0x0[0x317acc8];
    base::math::Matrix44 field_0x317acc8;
    base::math::Matrix44 field_0x317ad08;
    base::math::Matrix44 field_0x317ad48;
    base::math::Matrix44 field_0x317ad88;
    u8 pad_0x317adc8[0x10];
    u64 field_0x317add8;
    u64 field_0x317ade0;
    u8 pad_0x317ade8[0x8];
    u64 field_0x317adf0;
    u64 field_0x317adf8;
    u8 pad_0x317ae00[0x168];
    UnkUniformTables* field_0x317af68;
    void* field_0x317af70;
};
static_assert(__builtin_offsetof(UnkGfx_l1d3320, field_0x317add8) == 0x317add8, "");
static_assert(__builtin_offsetof(UnkGfx_l1d3320, field_0x317af68) == 0x317af68, "");

struct UnkObject_l1d3320 {
    u8 pad_0x0[0xa8];
    f32 field_0xa8[3];
    f32 field_0xb4[3];
};

void fn_71001d3320(UnkGfx_l1d3320* self, UnkObject_l1d3320* object) {
    if (self->field_0x317add8)
        fn_710015e4b0(self->field_0x317af68, 0, self->field_0x317add8, 4, 1, &self->field_0x317ad08, 1);
    if (self->field_0x317ade0)
        fn_710015e4b0(self->field_0x317af68, 0, self->field_0x317ade0, 4, 1, &self->field_0x317acc8, 1);
    if (self->field_0x317adf0)
        fn_710015e4b0(self->field_0x317af68, 0, self->field_0x317adf0, 4, 1, &self->field_0x317ad48, 1);
    if (self->field_0x317adf8)
        fn_710015e4b0(self->field_0x317af68, 0, self->field_0x317adf8, 4, 1, &self->field_0x317ad88, 1);

    u64 location;
    f32 v[3];
    if (fn_71001aa0b4(self->field_0x317af70, 0, 0x58, &location)) {
        v[0] = object->field_0xa8[0];
        v[1] = object->field_0xa8[1];
        v[2] = object->field_0xa8[2];
        fn_710015e1f0(self->field_0x317af68, 0, location, 3, v);
    }
    if (fn_71001aa0b4(self->field_0x317af70, 0, 0x75, &location)) {
        v[0] = object->field_0xb4[0];
        v[1] = object->field_0xb4[1];
        v[2] = object->field_0xb4[2];
        fn_710015e1f0(self->field_0x317af68, 0, location, 3, v);
    }
    if (fn_71001aa0b4(self->field_0x317af70, 1, 0x58, &location)) {
        v[0] = object->field_0xa8[0];
        v[1] = object->field_0xa8[1];
        v[2] = object->field_0xa8[2];
        fn_710015e1f0(self->field_0x317af68, 1, location, 3, v);
    }
    if (fn_71001aa0b4(self->field_0x317af70, 1, 0x75, &location)) {
        v[0] = object->field_0xb4[0];
        v[1] = object->field_0xb4[1];
        v[2] = object->field_0xb4[2];
        fn_710015e1f0(self->field_0x317af68, 1, location, 3, v);
    }
    if (fn_71001aa0b4(self->field_0x317af70, 1, 0, &location))
        fn_710015e4b0(self->field_0x317af68, 1, location, 4, 1, &self->field_0x317acc8, 1);
    if (fn_71001aa0b4(self->field_0x317af70, 1, 0xc, &location))
        fn_710015e4b0(self->field_0x317af68, 1, location, 4, 1, &self->field_0x317ad48, 1);
    if (fn_71001aa0b4(self->field_0x317af70, 1, 1, &location))
        fn_710015e4b0(self->field_0x317af68, 1, location, 4, 1, &self->field_0x317ad08, 1);
    if (fn_71001aa0b4(self->field_0x317af70, 1, 0xd, &location))
        fn_710015e4b0(self->field_0x317af68, 1, location, 4, 1, &self->field_0x317ad88, 1);
    if (fn_71001aa0b4(self->field_0x317af70, 2, 0x58, &location)) {
        v[0] = object->field_0xa8[0];
        v[1] = object->field_0xa8[1];
        v[2] = object->field_0xa8[2];
        fn_710015e1f0(self->field_0x317af68, 2, location, 3, v);
    }
    if (fn_71001aa0b4(self->field_0x317af70, 2, 0x75, &location)) {
        v[0] = object->field_0xb4[0];
        v[1] = object->field_0xb4[1];
        v[2] = object->field_0xb4[2];
        fn_710015e1f0(self->field_0x317af68, 2, location, 3, v);
    }
}
