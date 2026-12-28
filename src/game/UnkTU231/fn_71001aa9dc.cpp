// Unit 231 (msapi::res::CCameraAnimationResource): moves three tracks of a resource block from one base address
// to another, with the pointer each holds.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBlockRelocation.h"
#include "game/UnkTU231.h"
#include "types.h"

struct Unk1_71001aa9dc {
    u8 pad_0x0[0x18];
    u8* field_0x18;  // 0x18
};

struct Unk0_71001aa9dc {
    Unk1_71001aa9dc* field_0x0;  // 0x0
    Unk1_71001aa9dc* field_0x8;  // 0x8
    Unk1_71001aa9dc* field_0x10;  // 0x10
};

void fn_71001aa9dc(UnkOwner_71001aa9dc* self, Unk0_71001aa9dc* set, u64 from, u64 to) {
    u8* const current = reinterpret_cast<u8*>(self->block);
    u8* const old_base = reinterpret_cast<u8*>(from);
    u8* const new_base = reinterpret_cast<u8*>(to);
    RelocateTrack(set->field_0x0, current, old_base, new_base);
    RelocateTrack(set->field_0x8, current, old_base, new_base);
    RelocateTrack(set->field_0x10, current, old_base, new_base);
}
