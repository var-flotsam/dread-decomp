// CDaivoAIComponent's unit: the constructor. The base AI component constructor (fn_71006c5c40), the vtable,
// three callback lists at +0x147c0, +0x14800 and +0x14840 (written out flat), the attack at +0x14898, then
// the post-construction virtual call (slot 3).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CDaivoAIComponent.h"
#include "game/UnkTU341.h"
#include "types.h"

char* fn_71006c5c40(char* p0);
char* fn_71004dc040(char* p0);

struct UnkDaivoAIComponent_l4dfb98 {
    void** vtable;
    u8 pad_0x8[0x147b8];
    void** field_0x147c0;
    u64 field_0x147c8;
    u64 field_0x147d0;
    u32 field_0x147d8;
    bool field_0x147dc;
    u32 field_0x147e0;
    base::IAllocator* field_0x147e8;
    u32 field_0x147f0;
    u64 field_0x147f8;
    void** field_0x14800;
    u64 field_0x14808;
    u64 field_0x14810;
    u32 field_0x14818;
    bool field_0x1481c;
    u32 field_0x14820;
    base::IAllocator* field_0x14828;
    u32 field_0x14830;
    u64 field_0x14838;
    void** field_0x14840;
    u64 field_0x14848;
    u64 field_0x14850;
    u32 field_0x14858;
    bool field_0x1485c;
    u32 field_0x14860;
    base::IAllocator* field_0x14868;
    u32 field_0x14870;
    u64 field_0x14878;
    u8 pad_0x14880[0x8];
    f32 field_0x14888;
    u8 pad_0x1488c[4];
    u64 field_0x14890;
    u8 field_0x14898[8];
};

void fn_71004dfb98(UnkDaivoAIComponent_l4dfb98* self) {
    fn_71006c5c40(reinterpret_cast<char*>(self));
    self->vtable = &g_unk_7101a40960[2];
    self->field_0x147c0 = &g_unk_7101a20998[2];
    self->field_0x147c8 = 0;
    self->field_0x147d0 = 0;
    self->field_0x147d8 = 10;
    self->field_0x147dc = true;
    self->field_0x147e0 = 0xf;
    self->field_0x147e8 = GetDefaultAllocator();
    self->field_0x147f0 = 0;
    self->field_0x147f8 = 0;
    self->field_0x14800 = &g_unk_7101a20998[2];
    self->field_0x147c0 = &g_unk_7101a20950[2];
    self->field_0x14808 = 0;
    self->field_0x14810 = 0;
    self->field_0x14818 = 10;
    self->field_0x1481c = true;
    self->field_0x14820 = 0xf;
    self->field_0x14828 = GetDefaultAllocator();
    self->field_0x14830 = 0;
    self->field_0x14838 = 0;
    self->field_0x14840 = &g_unk_7101a20998[2];
    self->field_0x14800 = &g_unk_7101a20950[2];
    self->field_0x14848 = 0;
    self->field_0x14850 = 0;
    self->field_0x14858 = 10;
    self->field_0x1485c = true;
    self->field_0x14860 = 0xf;
    self->field_0x14868 = GetDefaultAllocator();
    self->field_0x14870 = 0;
    self->field_0x14840 = &g_unk_7101a20950[2];
    self->field_0x14878 = 0;
    self->field_0x14888 = -1.0f;
    self->field_0x14890 = 0;
    fn_71004dc040(reinterpret_cast<char*>(self->field_0x14898));
    reinterpret_cast<void (*)(UnkDaivoAIComponent_l4dfb98*)>(self->vtable[3])(self);
}
