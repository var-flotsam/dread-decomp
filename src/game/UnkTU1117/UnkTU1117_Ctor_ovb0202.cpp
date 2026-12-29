// Unit 1117 of tools/tu_map.py (no class hint): the constructor of an object with a vtable
// (g_unk_7101a6b858) and a sub-object (+0xb0, g_unk_7101a59f90) after its base (fn_7100703814, which
// takes the id the constructor was given).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU1124.h"
#include "game/behaviortree/CQuetzoaFollowInPathAction.h"
#include "game/behaviortree/UnkOptVec3_l5a5b98.h"
#include "types.h"

struct UnkUnit1124Object;

extern void* g_unk_7101a6b858[];

// The sub-object at +0xb0 (a vtable, then flags and words).
struct UnkSub1117_b0202 {
    void** vtable;
    UnkOptVec3_l5a5b98 field_0x8;
    u8 pad_0x18[0x4];
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20[2];
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;
    u8 pad_0x38[8];
    u8 field_0x40;
    u8 pad_0x41[7];
    u8 field_0x48;
    u8 pad_0x49[7];
    u8 field_0x50;
    u8 pad_0x51;
    u8 field_0x52;
    u8 pad_0x53;
    UnkOptVec3_l5a5b98 field_0x54;
};

struct UnkObject1117_b0202 {
    void** vtable;                    // 0x0
    u8 pad_0x8[0xa8];
    UnkSub1117_b0202 sub;             // 0xb0
    bool field_0x118;
    f32 field_0x11c;
};

void fn_71006fbbfc(UnkObject1117_b0202* self, u32 id) {
    fn_7100703814(reinterpret_cast<UnkUnit1124Object*>(self), id);
    self->vtable = g_unk_7101a6b858 + 2;
    self->sub.field_0x1c = 0;
    self->sub.field_0x8.Clear();
    self->sub.field_0x20[0] = 0;
    self->sub.field_0x20[1] = 0;
    self->sub.field_0x30 = 0;
    self->sub.vtable = g_unk_7101a59f90 + 2;
    self->sub.field_0x40 = 0;
    self->sub.field_0x48 = 0;
    self->sub.field_0x50 = 0;
    self->sub.field_0x52 = 0;
    self->sub.field_0x54.Clear();
    self->sub.field_0x34 = 3;
    self->field_0x118 = false;
    self->field_0x11c = 0.0f;
}
