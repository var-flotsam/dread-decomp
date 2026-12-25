// Constructor of a widget-like object (0x108+ bytes): sets the base vtable, an empty string id,
// the default state and flags, then the derived vtable, builds the member at +0x108 from the
// argument, calls virtual slot 0x50 and then clears one flag and sets two fields.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkInitRecord_0x5c.h"
#include "game/UnkSphere.h"
#include "game/UnkTU0.h"
#include "game/UnkTU308.h"
#include "game/UnkWidgetMember.h"
#include "game/UnkWidgetVtable.h"
#include "types.h"

inline void* operator new(u64, void* p) { return p; }

extern void* g_unk_7101a1fa10[];

struct UnkWidgetArg;
UnkWidgetMember fn_7100151320(UnkWidgetArg* a);

struct UnkWidget_710020b8dc {
    void** vtable_0x0;
    void* field_0x8;
    u8 id_0x10[8];
    u8 sub_0x18[0x5c];
    s32 field_0x74;
    void* field_0x78;
    UnkSphere sub_0x80;
    s32 field_0xd0, field_0xd4, field_0xd8, field_0xdc;
    f32 field_0xe0;
    s32 field_0xe4, field_0xe8, field_0xec, field_0xf0;
    u8 flag_0xf4, flag_0xf5, flag_0xf6, flag_0xf7, flag_0xf8, flag_0xf9, flag_0xfa, flag_0xfb,
        flag_0xfc, flag_0xfd;
    u8 pad_0xfe[2];
    u32 field_0x100;
    u8 pad_0x104[4];
    UnkWidgetMember member_0x108;
};

typedef void (*UnkVf50)(UnkWidget_710020b8dc*, int);

void fn_710020b8dc(UnkWidget_710020b8dc* self, UnkWidgetArg* a) {
    self->field_0x8 = nullptr;
    self->vtable_0x0 = g_unk_7101a1f000 + 2;
    CStrId_Construct(self->id_0x10, "", true);
    fn_7100025624(self->sub_0x18);
    self->field_0x74 = -1;
    self->field_0x78 = nullptr;
    fn_710021685c(&self->sub_0x80);
    self->field_0xd0 = 0;
    self->field_0xd4 = 0;
    self->field_0xd8 = -1;
    self->field_0xdc = -1;
    self->field_0xe0 = -1.0f;
    self->field_0xe4 = 0;
    self->field_0xe8 = 0;
    self->field_0xec = 0;
    self->field_0xf0 = 0;
    self->flag_0xf4 = 0;
    self->flag_0xf5 = 1;
    self->flag_0xf6 = 1;
    self->flag_0xf7 = 1;
    self->flag_0xf8 = 1;
    self->flag_0xf9 = 0;
    self->flag_0xfa = 1;
    self->flag_0xfb = 1;
    self->flag_0xfc = 1;
    self->flag_0xfd = 1;
    self->field_0x100 = 0x600d600d;
    self->vtable_0x0 = g_unk_7101a1fa10 + 2;
    new (&self->member_0x108) UnkWidgetMember(fn_7100151320(a));
    fn_710021693c(&self->sub_0x80, 0.0f);
    ((UnkVf50)self->vtable_0x0[10])(self, 1);
    self->flag_0xf7 = 0;
    self->flag_0xf5 = 1;
    self->field_0xd4 = 1;
}
