// Unit 252 (tools/tu_map.py): the constructor of a 0x1c0-byte object built like the decal projector (the
// same header words and bounding sphere), with an identity matrix, an owner list and the "mp_vcolor"
// resource.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAtExit.h"
#include "base/global/CFilePathStrId.h"
#include "game/UnkSphere.h"
#include "game/UnkTU211.h"
#include "game/UnkTU228.h"
#include "game/UnkTU308.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkOwnerList_b0242;
void fn_7100199fcc(UnkOwnerList_b0242* self, void* owner);

// The owner list of UnkTU219_Init_ovb0242.cpp, seen from outside: its owner at +0x28.
struct UnkOwnerListView_l1bdeac {
    u8 pad_0x0[0x28];
    void* owner;  // 0x28
    u8 pad_0x30[0x8];
};

struct UnkPair_l1bdeac {
    u64 field_0x0;
    u64 field_0x8;
    bool field_0x10;
    u8 pad_0x11[0x7];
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
    f32 field_0x74[12];
    f32 matrix[16];  // 0xa4
    UnkDecalResource* resource;  // 0xe8
    UnkOwnerListView_l1bdeac list;  // 0xf0
    u64 field_0x128;
    u64 field_0x130;
    u16 field_0x138;
    u8 pad_0x13a[0x6];
    UnkPair_l1bdeac pairs[5];  // 0x140
    u64 field_0x1b8;
};
static_assert(__builtin_offsetof(UnkVColor_l1bdeac, resource) == 0xe8, "layout");
static_assert(sizeof(UnkVColor_l1bdeac) == 0x1c0, "layout");

void fn_71001bdeac(void* p) {
    auto* self = static_cast<UnkVColor_l1bdeac*>(p);
    self->field_0x0 = 0;
    self->field_0x4 = 0;
    self->field_0x8 = -1;
    self->field_0x18 = 0;
    self->field_0x10 = nullptr;
    fn_710021685c(&self->sphere);
    self->field_0x70 = false;
    for (int i = 0; i < 12; i++)
        self->field_0x74[i] = 0.0f;
    for (int i = 0; i < 16; i++)
        self->matrix[i] = 0.0f;
    for (int i = 0; i < 4; i++)
        self->matrix[i * 5] = 1.0f;
    self->resource = nullptr;
    fn_7100199fcc(reinterpret_cast<UnkOwnerList_b0242*>(&self->list), nullptr);
    self->field_0x128 = 0;
    self->field_0x130 = 0;
    self->field_0x138 = 0;
    for (int i = 0; i < 5; i++) {
        self->pairs[i].field_0x0 = 0;
        self->pairs[i].field_0x8 = 0;
        self->pairs[i].field_0x10 = false;
    }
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
