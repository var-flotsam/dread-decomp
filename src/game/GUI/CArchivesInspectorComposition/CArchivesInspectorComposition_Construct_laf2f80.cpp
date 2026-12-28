// GUI::CArchivesInspectorComposition's unit: the constructor. After the display object base it sets two
// callbacks on itself, the vtable, three empty arrays and a few fields, then calls its own vf_0x18.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkGuiDisplayObject.h"
#include "types.h"

extern void* g_unk_7101a97e00[];
u32 fn_7100af307c(char* p0);
u32 fn_7100af3098();

struct UnkArchivesInspector_laf2f80 {
    void** vtable;
    u8 pad_0x8[0x230 - 0x8];
    void* field_0x230;
    void* field_0x238;
    u32 (*field_0x240)(char*);
    void* field_0x248;
    void* field_0x250;
    u32 (*field_0x258)();
    u64 field_0x260;
    u64 field_0x268;
    u32 field_0x270;
    bool field_0x274;
    u32 field_0x278;
    base::IAllocator* field_0x280;
    u64 field_0x288;
    u64 field_0x290;
    u32 field_0x298;
    bool field_0x29c;
    u32 field_0x2a0;
    base::IAllocator* field_0x2a8;
    u64 field_0x2b0;
    u64 field_0x2b8;
    u32 field_0x2c0;
    bool field_0x2c4;
    u32 field_0x2c8;
    base::IAllocator* field_0x2d0;
    bool field_0x2d8;
    u64 field_0x2e0;
    u64 field_0x2e8;
    u64 field_0x2f0;
    u64 field_0x2f8;
    u64 field_0x300;
    bool field_0x308;
    f32 field_0x30c;
};
static_assert(__builtin_offsetof(UnkArchivesInspector_laf2f80, field_0x2d0) == 0x2d0, "layout");
static_assert(__builtin_offsetof(UnkArchivesInspector_laf2f80, field_0x30c) == 0x30c, "layout");

void fn_7100af2f80(UnkArchivesInspector_laf2f80* self) {
    fn_71011d8d24(self);
    self->vtable = g_unk_7101a97e00 + 2;
    self->field_0x230 = nullptr;
    self->field_0x238 = self;
    self->field_0x240 = fn_7100af307c;
    self->field_0x248 = nullptr;
    self->field_0x250 = self;
    self->field_0x258 = fn_7100af3098;
    self->field_0x260 = 0;
    self->field_0x268 = 0;
    self->field_0x270 = 10;
    self->field_0x274 = true;
    self->field_0x278 = 15;
    self->field_0x280 = GetDefaultAllocator();
    self->field_0x288 = 0;
    self->field_0x290 = 0;
    self->field_0x298 = 10;
    self->field_0x29c = true;
    self->field_0x2a0 = 15;
    self->field_0x2a8 = GetDefaultAllocator();
    self->field_0x2b0 = 0;
    self->field_0x2b8 = 0;
    self->field_0x2c0 = 10;
    self->field_0x2c4 = true;
    self->field_0x2c8 = 15;
    self->field_0x2d0 = GetDefaultAllocator();
    self->field_0x2d8 = false;
    self->field_0x2e0 = 0;
    self->field_0x2e8 = 0;
    self->field_0x2f0 = 0;
    self->field_0x2f8 = 0;
    self->field_0x300 = 0;
    self->field_0x308 = true;
    self->field_0x30c = -1.0f;
    reinterpret_cast<void (*)(UnkArchivesInspector_laf2f80*)>(self->vtable[3])(self);
}
