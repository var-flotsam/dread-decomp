// GUI::CScene3D's unit: the constructor of the 3D model scene. It runs the base constructor, sets the
// vtable and fills the members with their defaults.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNamedRegistry.h"
#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"
#include "base/math/CVector.h"
#include "game/CPhotoModeCameraCtrl.h"
#include "game/GUI/CScene3D.h"
#include "types.h"
#include "game/UnkTU57.h"

extern u32 g_unk_710164d27c;
extern u32 g_unk_710164d278;
extern u32 g_unk_710164d274;

struct UnkScene3DCtor_lb72380 {
    void** vtable;
    u8 pad_0x8[0x280];
    u8 name[0x30];  // 0x288
    s32 frame;      // 0x2b8
    u8 pad_0x2bc[0x24];
    u8 field_0x2e0[0x30];
    u32 field_0x310;
    base::math::CVector3D field_0x314;
    base::math::CVector3D field_0x320;
    u8 pad_0x32c[0xc];
    u8 field_0x338[0x30];
    u8 pad_0x368[0x8];
    void** list_vtable;  // 0x370
    u32 list_count;      // 0x378
    u8 pad_0x37c[0x4];
    void* list_head;  // 0x380
    void* list_tail;  // 0x388
    base::IAllocator* allocator;  // 0x390
    u32 field_0x398;
    u8 pad_0x39c[0x4];
    u32 field_0x3a0;
    u32 field_0x3a4;
    u32 field_0x3a8;
    base::math::CVector3D field_0x3ac;
    base::math::CVector3D field_0x3b8;
    f32 field_0x3c4;
    u8 pad_0x3c8[0x8];
    u8 maps[0x98];  // 0x3d0
    u16 field_0x468;
    u8 pad_0x46a[0x6];
    u8 item[0x38];  // 0x470
    u8 pad_0x4a8[0x968];
    void* field_0xe10;
    u8 field_0xe18[0x30];
    u64 field_0xe48;
    u16 field_0xe50;
};
static_assert(__builtin_offsetof(UnkScene3DCtor_lb72380, field_0xe50) == 0xe50, "layout");
static_assert(__builtin_offsetof(UnkScene3DCtor_lb72380, field_0xe18) == 0xe18, "layout");
static_assert(__builtin_offsetof(UnkScene3DCtor_lb72380, maps) == 0x3d0, "layout");

struct UnkGuiModel3D;
struct UnkScene3DMaps_ovb0076;
void fn_71011f3c4c(UnkGuiModel3D* self);  // the base constructor (src/game/GUI/CModel3D.cpp)
void fn_7100b724a4(UnkScene3DMaps_ovb0076* maps);  // src/game/GUI/CScene3D/CScene3D_Model_ovb0076.cpp

// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_7100b72380(UnkScene3DCtor_lb72380* self) {
    fn_71011f3c4c(reinterpret_cast<UnkGuiModel3D*>(self));
    self->vtable = &g_unk_7101a9e968[2];
    CRntString_ConstructFromCString(reinterpret_cast<base::UnkNamedEntry*>(self->name), g_empty_text);
    self->frame = 0x7fffffff;
    fn_710007e6c4(self->field_0x2e0);
    u32 value = g_unk_710164d27c;
    self->field_0x310 = value;
    self->field_0x314.x = 0.0f;
    self->field_0x314.y = 0.0f;
    self->field_0x314.z = 0.0f;
    self->field_0x320.x = 0.0f;
    self->field_0x320.y = 0.0f;
    self->field_0x320.z = 0.0f;
    fn_710007e6c4(self->field_0x338);
    self->list_vtable = &g_unk_7101a9ebb8[2];
    self->list_count = 0;
    self->list_head = nullptr;
    self->list_tail = nullptr;
    self->allocator = GetDefaultAllocator();
    self->field_0x3a8 = value;
    self->field_0x398 = 0x13;
    self->field_0x3a0 = g_unk_710164d278;
    self->field_0x3a4 = g_unk_710164d274;
    self->field_0x3ac.x = 0.0f;
    self->field_0x3ac.y = 0.0f;
    self->field_0x3ac.z = 0.0f;
    self->field_0x3b8.x = 0.0f;
    self->field_0x3b8.y = 0.0f;
    self->field_0x3b8.z = -1.0f;
    self->field_0x3c4 = -500.0f;
    fn_7100b724a4(reinterpret_cast<UnkScene3DMaps_ovb0076*>(self->maps));
    self->field_0x468 = 0;
    fn_71009ca9fc(self->item, "GUIScene3D", 0x330c00);
    self->field_0xe10 = nullptr;
    fn_710007e6c4(self->field_0xe18);
    self->field_0xe48 = 0x3f80000000000000ull;
    self->field_0xe50 = 0x100;
}
