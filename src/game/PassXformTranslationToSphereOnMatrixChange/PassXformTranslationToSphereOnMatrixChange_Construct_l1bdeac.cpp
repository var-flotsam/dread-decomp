// Unit 252 (hint PassXformTranslationToSphereOnMatrixChange): the constructor of a 0x1c0-byte object with
// a bounding sphere, an identity matrix, an owner list and the "mp_vcolor" resource.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkAtExit.h"
#include "base/global/CFilePathStrId.h"
#include "base/math/Matrix44.h"
#include "game/UnkSphere.h"
#include "game/UnkTU211.h"
#include "game/UnkTU228.h"
#include "game/UnkTU308.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkOwnerList_b0242;
void fn_7100199fcc(UnkOwnerList_b0242* self, void* owner);

// The owner list fn_7100199fcc builds, seen from outside: its owner at +0x28.
struct UnkOwnerListView_l1bdeac {
    u8 pad_0x0[0x28];
    void* owner;  // 0x28
    u8 pad_0x30[0x8];
};

struct UnkPoint_l1bdeac {
    f32 x, y, z;
    UnkPoint_l1bdeac() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct UnkSlot_l1bdeac {
    u64 field_0x0;
    u64 field_0x8;
    bool field_0x10;
    UnkSlot_l1bdeac() : field_0x0(0), field_0x8(0), field_0x10(false) {}
};

struct UnkVColor_l1bdeac {
    u32 field_0x0;
    u32 field_0x4;
    s32 field_0x8;
    u32 field_0xc;
    UnkVColor_l1bdeac* field_0x10;
    u32 field_0x18;
    u32 field_0x1c;
    UnkSphere sphere;  // 0x20
    bool field_0x70;
    UnkPoint_l1bdeac points[4];  // 0x74
    base::math::Matrix44 matrix;  // 0xa4
    UnkDecalResource* resource;  // 0xe8
    UnkOwnerListView_l1bdeac list;  // 0xf0
    u64 field_0x128;
    u64 field_0x130;
    u16 field_0x138;
    UnkSlot_l1bdeac slots[5];  // 0x140
    u64 field_0x1b8;
};
static_assert(__builtin_offsetof(UnkVColor_l1bdeac, resource) == 0xe8, "layout");
static_assert(sizeof(UnkVColor_l1bdeac) == 0x1c0, "layout");

static inline void SetIdentity(base::math::Matrix44& matrix) {
    for (int i = 0; i < 16; i++)
        matrix.m[i] = 0.0f;
    matrix.m[15] = 1.0f;
    matrix.m[10] = 1.0f;
    matrix.m[5] = 1.0f;
    matrix.m[0] = 1.0f;
}

void fn_71001bdeac(void* object) {
    auto* self = static_cast<UnkVColor_l1bdeac*>(object);
    self->field_0x0 = 0;
    self->field_0x4 = 0;
    self->field_0x8 = -1;
    self->field_0x18 = 0;
    self->field_0x10 = nullptr;
    fn_710021685c(&self->sphere);
    self->field_0x70 = false;
    for (UnkPoint_l1bdeac& point : self->points)
        new (&point) UnkPoint_l1bdeac();
    SetIdentity(self->matrix);
    self->resource = nullptr;
    fn_7100199fcc(reinterpret_cast<UnkOwnerList_b0242*>(&self->list), nullptr);
    self->field_0x128 = 0;
    self->field_0x130 = 0;
    self->field_0x138 = 0;
    for (UnkSlot_l1bdeac& slot : self->slots)
        new (&slot) UnkSlot_l1bdeac();
    self->field_0x1b8 = 0;
    self->field_0x0 = 0x2000;
    self->field_0x4 = 1;
    self->field_0x10 = self;
    static CFilePathStrId s_path("mp_vcolor", true);
    UnkDecalResource* old = self->resource;
    UnkDecalResource* resource = fn_710019ffe8(g_unk_716e352450, &s_path, true);
    self->resource = resource;
    self->list.owner = resource;
    if (old)
        fn_71001a080c(g_unk_716e352450, old);
}
