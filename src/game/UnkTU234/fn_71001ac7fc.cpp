// Unit 234 (msapi::res::CLightResource): moves four tracks of a resource block from one base address to
// another, with the pointer each holds.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBlockRelocation.h"
#include "types.h"

struct Unk1_71001ac7fc {
    u8 pad_0x0[0x18];
    u8* field_0x18;  // 0x18
};

struct Unk0_71001ac7fc {
    Unk1_71001ac7fc* field_0x0;  // 0x0
    Unk1_71001ac7fc* field_0x8;  // 0x8
    Unk1_71001ac7fc* field_0x10;  // 0x10
    Unk1_71001ac7fc* field_0x18;  // 0x18
};

struct UnkOwner_71001ac7fc {
    u64 block;  // 0x0: where the block is now
};

void fn_71001ac7fc(UnkOwner_71001ac7fc* self, Unk0_71001ac7fc* set, u64 from, u64 to) {
    u8* const current = reinterpret_cast<u8*>(self->block);
    u8* const old_base = reinterpret_cast<u8*>(from);
    u8* const new_base = reinterpret_cast<u8*>(to);
    RelocateTrack(set->field_0x0, current, old_base, new_base);
    RelocateTrack(set->field_0x8, current, old_base, new_base);
    RelocateTrack(set->field_0x10, current, old_base, new_base);
    RelocateTrack(set->field_0x18, current, old_base, new_base);
}
