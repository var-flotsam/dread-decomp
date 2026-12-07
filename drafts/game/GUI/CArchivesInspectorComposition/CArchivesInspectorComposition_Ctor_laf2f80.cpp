// GUI::CArchivesInspectorComposition's unit: the constructor. After the display object base, it
// sets the vtable, clears two callback slots and builds three arrays (flags 0xf) and a few
// fields, then calls its own vtable slot 3. Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkGuiDisplayObject.h"
#include "types.h"

extern void* g_unk_7101a97e00[];
u32 fn_7100af307c(char* p0);
u32 fn_7100af3098();

struct UnkArchivesCtorBase_laf2f80 : UnkGuiDisplayObject {
    u8 pad_0x8[0x228];
};

struct UnkArchivesArray_laf2f80 {
    void* data;
    u64 count;
    u32 step;
    bool grow;
    u32 flags;
    base::IAllocator* allocator;
};

static void InitArray(UnkArchivesArray_laf2f80& array) {
    array.data = nullptr;
    array.count = 0;
    array.step = 10;
    array.grow = true;
    array.flags = 0xf;
    array.allocator = GetDefaultAllocator();
}

struct UnkArchivesCtor_laf2f80 {
    void** vtable;
    u8 pad_0x8[0x228];
    void* first_set;
    void* first_object;
    u32 (*first_fn)(char*);
    void* second_set;
    void* second_object;
    u32 (*second_fn)();
    UnkArchivesArray_laf2f80 list_a;
    UnkArchivesArray_laf2f80 list_b;
    UnkArchivesArray_laf2f80 list_c;
    bool field_0x2d8;
    u8 pad_0x2d9[7];
    u64 field_0x2e0;
    u64 field_0x2e8;
    u64 field_0x2f0;
    u64 field_0x2f8;
    u64 field_0x300;
    bool field_0x308;
    f32 field_0x30c;
};

void fn_7100af2f80(UnkArchivesCtor_laf2f80* self) {
    fn_71011d8d24(reinterpret_cast<UnkGuiDisplayObject*>(self));
    self->first_set = nullptr;
    self->first_object = self;
    self->first_fn = fn_7100af307c;
    self->second_set = nullptr;
    self->second_object = self;
    self->second_fn = fn_7100af3098;
    self->vtable = &g_unk_7101a97e00[2];
    InitArray(self->list_a);
    InitArray(self->list_b);
    InitArray(self->list_c);
    self->field_0x2d8 = false;
    self->field_0x2e0 = 0;
    self->field_0x2e8 = 0;
    self->field_0x2f0 = 0;
    self->field_0x2f8 = 0;
    self->field_0x300 = 0;
    self->field_0x308 = true;
    self->field_0x30c = -1.0f;
    reinterpret_cast<void (*)(UnkArchivesCtor_laf2f80*)>(self->vtable[3])(self);
}
