// CSoundSystemATK unit (tools/tu_map.py): builds a kind-1 command record on the stack (its head
// cleared, then filled from the arguments) and hands it to fn_71000f44cc.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

#pragma pack(push, 4)
struct UnkSoundCommand {
    u32 kind;
    u32 id;
    u32 field_0x8;
    u64 field_0xc;
    u32 field_0x14;
    u32 field_0x18;
    u32 field_0x1c;
    u32 field_0x20;
    u8 payload_0x24[0xe4];
};
#pragma pack(pop)

void fn_71000f44cc(void* self, void* target, UnkSoundCommand* command);

void fn_71000f4488(void* self, void* target, u32 id, u64 a, u32 b, u32 c, u32 d) {
    UnkSoundCommand cmd;
    cmd.kind = 0;
    cmd.id = 0;
    cmd.field_0x8 = 0;
    cmd.field_0xc = 0;
    cmd.field_0x14 = 0;
    cmd.field_0x18 = 0;
    cmd.field_0x1c = 0;
    cmd.field_0x20 = 0;
    cmd.kind = 1;
    cmd.id = id;
    cmd.field_0xc = a;
    cmd.field_0x14 = b;
    cmd.field_0x18 = c;
    cmd.field_0x1c = d;
    fn_71000f44cc(self, target, &cmd);
}
