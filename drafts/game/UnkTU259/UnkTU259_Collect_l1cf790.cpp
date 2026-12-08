// Engine unit 259 (graphics): rebuilds the draw object list, either from the queued sources (packing a
// code for each placed one) or from the fixed object array. Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/UnkTU54.h"
#include "game/UnkTU259.h"
#include "types.h"

struct UnkPackKind_ovb0262k {
    u8 pad_0x0[8];
    u32 kind;  // 0x8
};
struct UnkPackContext_ovb0262k;

struct UnkPackScratch_l1cf790 {
    u8 data[0x28];
};

struct UnkSourceData_l1cf790 {
    u8 pad_0x0[0x48];
    base::math::Vector3 position;  // 0x48
    u8 pad_0x54[0xc];
    f32 field_0x60;
};

struct UnkSourceRef_l1cf790 {
    UnkSourceData_l1cf790* data;
    u8 pad_0x8[0x10];
    u32 field_0x18;
};

struct UnkDrawObject_l1cf790 {
    u8 pad_0x0[0x18];
    UnkSourceRef_l1cf790* ref;                // 0x18
    UnkPackContext_ovb0262k* context;         // 0x20
    u32 code;                                 // 0x28
    u8 pad_0x2c[0x4];
    const UnkMat4f* matrix;                   // 0x30
    u8 pad_0x38[0x18];
};
static_assert(sizeof(UnkDrawObject_l1cf790) == 0x50, "");

struct UnkView_l1cf790 {
    u8 pad_0x0[0xa0];
    base::math::CVector3D position;  // 0xa0
};

struct UnkScene_l1cf790 {
    u8 pad_0x0[0x170];
    UnkView_l1cf790* view;  // 0x170
};

struct UnkPackState_l1cf790 {
    u32 mode;
    u8 pad_0x4[0x4];
    UnkPackKind_ovb0262k kind;  // 0x8
    u8 pad_0x14[0x4];
    u32 argument;  // 0x18
};

struct UnkGfx_l1cf790 {
    u8 pad_0x0[0x30];
    UnkScene_l1cf790* scene;  // 0x30
    u8 pad_0x38[0xf0];
    UnkDrawObject_l1cf790 fixed[0x2000];  // 0x128
    u32 fixed_count;                      // 0xa0128
    u8 pad_0xa012c[0xb0138 - 0xa012c];
    UnkDrawObject_l1cf790* sources[0x2000];  // 0xb0138
    u32 source_count;                        // 0xc0138
    u8 pad_0xc013c[0x4];
    UnkDrawObject_l1cf790* objects[0x2000];  // 0xc0140
    u32 object_count;                        // 0xd0140
    u8 pad_0xd0144[0x317a980 - 0xd0144];
    UnkPackState_l1cf790 pack;  // 0x317a980
};
static_assert(__builtin_offsetof(UnkGfx_l1cf790, fixed_count) == 0xa0128, "");
static_assert(__builtin_offsetof(UnkGfx_l1cf790, object_count) == 0xd0140, "");
static_assert(__builtin_offsetof(UnkGfx_l1cf790, pack) == 0x317a980, "");

void fn_710016998c(UnkPackScratch_l1cf790* scratch);
u32 fn_7100168f30(UnkPackKind_ovb0262k* self, u32 argument, u32 value, UnkPackContext_ovb0262k* context,
                  void* unused, const base::math::CVector3D* a, const base::math::CVector3D* b, f32 scale);
void fn_71001d2984(UnkGfx_l1cf790* self, u32 a, s32 last);

void fn_71001cf790(UnkGfxO_b0154* other, bool fromSources) {
    UnkGfx_l1cf790* self = reinterpret_cast<UnkGfx_l1cf790*>(other);
    self->object_count = 0;
    if (fromSources) {
        UnkPackState_l1cf790* state = &self->pack;
        UnkView_l1cf790* view = self->scene->view;
        state->mode = 2;
        state->kind.kind = 2;
        if (self->source_count == 0) {
            fn_71001d2984(self, 0, -1);
            return;
        }
        for (u64 i = 0; i < self->source_count; i++) {
            UnkDrawObject_l1cf790* object = self->sources[i];
            if (object->ref && object->code) {
                UnkSourceData_l1cf790* data = object->ref->data;
                base::math::Vector3 position = data->position;
                f32 scale = data->field_0x60;
                if (object->matrix)
                    position = TransformPointByMatrixWithPerspectiveDivide(object->matrix, &position);
                UnkPackScratch_l1cf790 scratch;
                fn_710016998c(&scratch);
                object->code = fn_7100168f30(&self->pack.kind, state->argument, object->ref->field_0x18,
                                             object->context, &scratch,
                                             reinterpret_cast<const base::math::CVector3D*>(&position),
                                             &view->position, scale);
            }
            self->objects[self->object_count++] = object;
        }
        fn_71001d2984(self, 0, self->object_count - 1);
    } else {
        u32 count = self->fixed_count;
        for (u32 i = 0; i < count; i++)
            self->objects[self->object_count++] = &self->fixed[i];
    }
}
