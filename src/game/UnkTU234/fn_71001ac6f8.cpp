// Unit 234 (msapi::res::CLightResource): moves three tracks of a resource block from one base address to
// another, with the pointer each holds.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBlockRelocation.h"
#include "types.h"

struct Unk1_71001ac6f8 {
    u8 pad_0x0[0x18];
    u8* field_0x18;  // 0x18
};

struct UnkLinks_71001ac6f8 {
    Unk1_71001ac6f8* field_0x0;  // 0x0
    Unk1_71001ac6f8* field_0x8;  // 0x8
    Unk1_71001ac6f8* field_0x10;  // 0x10
};

struct UnkOwner_71001ac6f8 {
    u64 block;  // 0x0: where the block is now
};

void fn_71001ac6f8(UnkOwner_71001ac6f8* self, UnkLinks_71001ac6f8* set, u8* from, u8* to) {
    u8* const current = reinterpret_cast<u8*>(self->block);
    RelocateTrack(set->field_0x0, current, from, to);
    RelocateTrack(set->field_0x8, current, from, to);
    RelocateTrack(set->field_0x10, current, from, to);
}
