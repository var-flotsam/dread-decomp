// GUI::CChozoGalleryBase: the constructor variant that ends in the object's own vf_0x18 (fn_7100af9c14).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/GUI/CChozoGalleryBase.h"
#include "game/UnkGuiDisplayObject.h"
#include "types.h"

struct UnkGallery_af9c14 {
    void** vtable;
    u8 pad_0x8[0x230 - 0x8];
    void* field_0x230;
    void* field_0x238;
    void (*field_0x240)();
    u64 field_0x248;
    u32 field_0x250;
    u16 field_0x254;
    u8 pad_0x256[2];
    u64 field_0x258;
    u64 field_0x260;
    u32 field_0x268;
    bool field_0x26c;
    u32 field_0x270;
    base::IAllocator* field_0x278;
    u64 field_0x280;
    u64 field_0x288;
    u32 field_0x290;
    bool field_0x294;
    u32 field_0x298;
    base::IAllocator* field_0x2a0;
    f32 field_0x2a8;
    u64 field_0x2b0;
};

void fn_7100af9c14(UnkGallery_af9c14* self) {
    fn_71011d8d24(self);
    self->field_0x230 = nullptr;
    self->field_0x240 = fn_7100af9cd0;
    self->field_0x238 = self;
    self->vtable = (2 + g_unk_7101a98af8);
    self->field_0x248 = 0;
    self->field_0x254 = 0;
    self->field_0x258 = 0;
    self->field_0x260 = 0;
    self->field_0x268 = 10;
    self->field_0x26c = true;
    self->field_0x270 = 15;
    self->field_0x278 = GetDefaultAllocator();
    self->field_0x280 = 0;
    self->field_0x288 = 0;
    self->field_0x290 = 10;
    self->field_0x294 = true;
    self->field_0x298 = 15;
    self->field_0x2a0 = GetDefaultAllocator();
    self->field_0x2a8 = -1.0f;
    self->field_0x2b0 = 0;
    reinterpret_cast<void (*)(UnkGallery_af9c14*)>(self->vtable[3])(self);
}
