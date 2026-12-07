// GUI::CChozoGalleryBase: the constructor variant that ends in the object's own vf_0x18 (fn_7100af9c14).
// Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "game/UnkGuiDisplayObject.h"
#include "types.h"

void fn_7100af9cd0();
extern void* g_unk_7101a98af8[];

struct UnkGalleryEntry_af9c14 {
    void* item;
    bool hidden;
};

struct UnkGallery_af9c14 {
    void** vtable;
    u8 pad_0x8[0x230 - 0x8];
    void* watch;
    void* watch_object;
    void (*watch_fn)();
    u64 field_0x248;
    u32 selected;
    u16 field_0x254;
    base::global::CRntVector<UnkGalleryEntry_af9c14> entries;
    base::global::CRntVector<u32> revealed;
    f32 field_0x2a0;
    void* inspector;
};

void fn_7100af9c14(UnkGallery_af9c14* self) {
    fn_71011d8d24(self);
    self->vtable = &g_unk_7101a98af8[2];
    self->watch = nullptr;
    self->watch_object = self;
    self->watch_fn = fn_7100af9cd0;
    self->field_0x248 = 0;
    self->field_0x254 = 0;
    new (&self->entries) base::global::CRntVector<UnkGalleryEntry_af9c14>(0xf);
    new (&self->revealed) base::global::CRntVector<u32>(0xf);
    self->field_0x2a0 = -1.0f;
    self->inspector = nullptr;
    reinterpret_cast<void (*)(UnkGallery_af9c14*)>(self->vtable[3])(self);
}
