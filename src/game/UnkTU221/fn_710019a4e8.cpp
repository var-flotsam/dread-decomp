// Unit 221: the billboard drawable's constructor: a table of `slotCount` entries, each given one 3x4
// matrix and one source slot, an identity matrix and a grey colour.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/Matrix44.h"
#include "game/UnkBillboardDrawable.h"
#include "game/UnkTU221.h"
#include "types.h"

#include <new>

// The full layouts this constructor writes (include/game/UnkBillboardDrawable.h has only the members the
// other functions read).
struct UnkBillboardDrawableSlot {
    f32* matrices;  // 0x0
    u32 field_0x8;
    s32 field_0xc;
    u32 count;  // 0x10
    const base::math::Matrix44** sources;  // 0x18
    u32 field_0x20;

    UnkBillboardDrawableSlot()
        : matrices(nullptr), field_0x8(0), field_0xc(-1), count(0), sources(nullptr), field_0x20(0) {}
};
static_assert(sizeof(UnkBillboardDrawableSlot) == 0x28, "UnkBillboardDrawableSlot placeholder layout");

struct UnkBillboardDrawableFields {
    u64 field_0x0;
    u64 field_0x8;
    u32 field_0x10;
    u32 count;  // 0x14
    UnkBillboardDrawableSlot* entries;  // 0x18
    f32 offset[3];  // 0x20
    f32 field_0x2c[11];
    f32 field_0x58[3];
    base::math::Matrix44 transform;  // 0x64
    f32 field_0xa4[24];
    f32 color[4];  // 0x104
    u32 field_0x114[4];
    u32 flags;  // 0x124
};
static_assert(sizeof(UnkBillboardDrawableFields) == 0x128, "UnkBillboardDrawableFields placeholder layout");

// The identity: all zero, then the diagonal.
static inline void SetIdentity(base::math::Matrix44* matrix) {
    for (f32& value : matrix->m)
        value = 0.0f;
    matrix->m[15] = 1.0f;
    matrix->m[10] = 1.0f;
    matrix->m[5] = 1.0f;
    matrix->m[0] = 1.0f;
}

// The constructor, under the name and signature game/UnkTU221.h declares it with (with the full layout here).
void fn_710019a4e8_l19a4e8(UnkBillboardDrawableFields* self, u32 a, u32 slotCount) asm("_Z13fn_710019a4e8P20UnkBillboardDrawablejj");
void fn_710019a4e8_l19a4e8(UnkBillboardDrawableFields* self, u32 a, u32 slotCount) {
    self->field_0x0 = 0;
    self->field_0x8 = 0;
    self->field_0x10 = 0;
    self->count = slotCount;
    self->entries =
        new (AllocateArray(slotCount * sizeof(UnkBillboardDrawableSlot), 0x1e)) UnkBillboardDrawableSlot[slotCount];

    for (u32 i = 0; i < 3; i++)
        self->offset[i] = 0.0f;
    for (u32 i = 0; i < 11; i++)
        self->field_0x2c[i] = 0.0f;
    for (u32 i = 0; i < 3; i++)
        self->field_0x58[i] = 0.0f;
    SetIdentity(&self->transform);
    for (int i = 0; i < 24; i++) {
        self->field_0xa4[i] = 0.0f;
    }
    self->color[0] = 0.25f;
    self->color[1] = 0.25f;
    self->color[2] = 0.25f;
    self->color[3] = 1.0f;
    for (int i = 0; i < 4; i++) {
        self->field_0x114[i] = 0;
    }
    self->flags = 0;

    for (u32 i = 0; i < self->count; i++) {
        self->entries[i].field_0x20 = 0;
        self->entries[i].count = 1;
        self->entries[i].sources = static_cast<const base::math::Matrix44**>(AllocateArray(sizeof(base::math::Matrix44*), 0x1e));
        self->entries[i].matrices = static_cast<f32*>(GetDefaultAllocator()->Allocate(12 * sizeof(f32), 8, 0x32));
        self->entries[i].sources[0] = nullptr;
    }
}
