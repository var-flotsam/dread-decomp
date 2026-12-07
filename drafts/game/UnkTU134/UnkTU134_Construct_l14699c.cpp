// tools/tu_map.py unit 134: constructor of a tagged object: vtables, widget sub-object at +0x28, a
// registered member at +0x168. Names and layouts are placeholders.
#include "game/UnkTU32.h"
#include "types.h"

struct UnkWidget_20823c;
struct UnkWidgetArg;
void fn_710020823c(UnkWidget_20823c* self, UnkWidgetArg* a);

extern char g_unk_7101a1c9e0[];

struct UnkTagged134_l14699c {
    void* vtable;
    u32 flags;
    u32 tag;
    void* resource;
    void* self;
    void* vtable_0x20;
    u8 sub[0x108];  // 0x28
    u64 field_0x130;
    u8 pad_0x138[0x28];
    u64 field_0x160;
    u8 member[0x8];  // 0x168
    u8 pad_0x170[0xd0];
    u8 flag_0x240;
    u8 pad_0x241[3];
    u32 field_0x244;
};
static_assert(__builtin_offsetof(UnkTagged134_l14699c, field_0x244) == 0x244, "layout");

void fn_710014699c(UnkTagged134_l14699c* self, UnkWidgetArg* arg) {
    self->resource = nullptr;
    self->flags = 0xff09f000;
    self->tag = 0x600d600d;
    self->vtable = g_unk_7101a1c9e0 + 0x10;
    self->vtable_0x20 = g_unk_7101a1c9e0 + 0x1d0;
    fn_710020823c(reinterpret_cast<UnkWidget_20823c*>(self->sub), arg);
    self->field_0x160 = 0;
    fn_71000255c4(self->member);
    self->flag_0x240 = 0;
    self->field_0x244 = 1;
    self->self = self;
    self->flags = (self->flags & 0xfffffe) | 0x6000001;
    self->field_0x160 = self->field_0x130;
    fn_7100025884(self->member, &self->vtable_0x20);
}
