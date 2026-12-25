// Unit 234 (msapi::res::CLightResource): moves the pointers of one list entry's data, and of the
// blocks it refers to, from one base address to another.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkOwner_71001ac6f8;
struct UnkLinks_71001ac6f8;
struct UnkOwner_71001ac7fc;
struct Unk0_71001ac7fc;

struct UnkTrack_71001ac448 {
    u8 pad_0x0[0x18];
    u8* field_0x18;  // 0x18
};

struct UnkData_71001ac448 {
    u8* field_0x0;  // 0x0
    u8 pad_0x8[0x88];
    UnkTrack_71001ac448* field_0x90;  // 0x90
    UnkTrack_71001ac448* field_0x98;  // 0x98
    UnkLinks_71001ac6f8* field_0xa0;  // 0xa0
    Unk0_71001ac7fc* field_0xa8;      // 0xa8
    Unk0_71001ac7fc* field_0xb0;      // 0xb0
    Unk0_71001ac7fc* field_0xb8;      // 0xb8
    Unk0_71001ac7fc* field_0xc0;      // 0xc0
    UnkLinks_71001ac6f8* field_0xc8;  // 0xc8
};

struct UnkBlock_71001ac2a8;

struct UnkOwner_71001ac2a8 {
    UnkBlock_71001ac2a8* block;  // 0x0
};

void fn_71001ac6f8(UnkOwner_71001ac6f8* owner, UnkLinks_71001ac6f8* links, u8* from, u8* to);
void fn_71001ac7fc(UnkOwner_71001ac7fc* owner, Unk0_71001ac7fc* set, u64 oldBase, u64 newBase);

// Makes the pointer stored at a location usable while the block is still at `current`.
static inline void Resolve(u64 location, u8* from, u8* current) {
    u64& address = *reinterpret_cast<u64*>(location);
    const u64 value = address;
    if (from == current || value == 0)
        return;
    address = reinterpret_cast<u64>(reinterpret_cast<u8*>(value) + (current - from));
}

// Stores the pointer at a location as it will be once the block is at `to`.
static inline void Rebase(u64 location, u8* from, u8* to) {
    u64& address = *reinterpret_cast<u64*>(location);
    const u64 value = address;
    if (from == to || value == 0)
        return;
    address = value + (to - from);
}

static inline void RelocateTrack(UnkTrack_71001ac448*& track, u8* current, u8* from, u8* to) {
    Resolve(reinterpret_cast<u64>(&track), from, current);
    if (track)
        Rebase(reinterpret_cast<u64>(&track->field_0x18), from, to);
    Rebase(reinterpret_cast<u64>(&track), current, to);
}

static inline void RelocateLinks(UnkOwner_71001ac2a8* self, UnkLinks_71001ac6f8*& links,
                                 u8* current, u8* from, u8* to) {
    Resolve(reinterpret_cast<u64>(&links), from, current);
    if (links)
        fn_71001ac6f8(reinterpret_cast<UnkOwner_71001ac6f8*>(self), links, from, to);
    Rebase(reinterpret_cast<u64>(&links), current, to);
}

static inline void RelocateSet(UnkOwner_71001ac2a8* self, Unk0_71001ac7fc*& set, u8* current,
                               u8* from, u8* to) {
    Resolve(reinterpret_cast<u64>(&set), from, current);
    if (set)
        fn_71001ac7fc(reinterpret_cast<UnkOwner_71001ac7fc*>(self), set,
                      reinterpret_cast<u64>(from), reinterpret_cast<u64>(to));
    Rebase(reinterpret_cast<u64>(&set), current, to);
}

void fn_71001ac448(UnkOwner_71001ac2a8* self, UnkData_71001ac448* data, u8* from, u8* to) {
    u8* const current = reinterpret_cast<u8*>(self->block);

    Rebase(reinterpret_cast<u64>(&data->field_0x0), from, to);

    RelocateTrack(data->field_0x90, current, from, to);
    RelocateTrack(data->field_0x98, current, from, to);
    RelocateLinks(self, data->field_0xa0, current, from, to);
    RelocateSet(self, data->field_0xa8, current, from, to);
    RelocateSet(self, data->field_0xb0, current, from, to);
    RelocateSet(self, data->field_0xb8, current, from, to);
    RelocateSet(self, data->field_0xc0, current, from, to);
    RelocateLinks(self, data->field_0xc8, current, from, to);
}
