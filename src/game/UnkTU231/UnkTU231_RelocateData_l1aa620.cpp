// Unit 231 (msapi::res::CCameraAnimationResource): moves the pointers of one list entry's data, and
// of the blocks it refers to, from one base address to another. Names and layouts are placeholders.
#include "types.h"

struct Unk0_71001aa9dc;
struct UnkNode_71001aa8c8;
struct UnkOwner_71001aa9dc;
struct UnkBlock_71001aa480;

struct UnkTrack_71001aa620 {
    u8 pad_0x0[0x18];
    u8* field_0x18;  // 0x18
};

struct UnkData_71001aa620 {
    u8* field_0x0;  // 0x0
    u8 pad_0x8[0x30];
    u8* field_0x38;  // 0x38
    u8 pad_0x40[0x18];
    UnkNode_71001aa8c8* field_0x58;   // 0x58
    Unk0_71001aa9dc* field_0x60;      // 0x60
    UnkTrack_71001aa620* field_0x68;  // 0x68
    UnkTrack_71001aa620* field_0x70;  // 0x70
    UnkTrack_71001aa620* field_0x78;  // 0x78
    UnkTrack_71001aa620* field_0x80;  // 0x80
    UnkTrack_71001aa620* field_0x88;  // 0x88
};

struct UnkOwner_71001aa480 {
    u8 pad_0x0[0x10];
    UnkBlock_71001aa480* block;  // 0x10
};

void fn_71001aa8c8(UnkOwner_71001aa9dc* self, UnkNode_71001aa8c8* node, u64 from, u64 to);
void fn_71001aa9dc(UnkOwner_71001aa9dc* self, Unk0_71001aa9dc* refs, u64 from, u64 to);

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

static inline void RelocateTrack(UnkTrack_71001aa620*& track, u8* current, u8* from, u8* to) {
    Resolve(reinterpret_cast<u64>(&track), from, current);
    if (track)
        Rebase(reinterpret_cast<u64>(&track->field_0x18), from, to);
    Rebase(reinterpret_cast<u64>(&track), current, to);
}

void fn_71001aa620(UnkOwner_71001aa480* self, UnkData_71001aa620* data, u8* from, u8* to) {
    UnkOwner_71001aa9dc* owner = reinterpret_cast<UnkOwner_71001aa9dc*>(self);
    u8* const current = reinterpret_cast<u8*>(self->block);

    Rebase(reinterpret_cast<u64>(&data->field_0x0), from, to);
    Rebase(reinterpret_cast<u64>(&data->field_0x38), from, to);

    Resolve(reinterpret_cast<u64>(&data->field_0x58), from, current);
    if (data->field_0x58)
        fn_71001aa8c8(owner, data->field_0x58, reinterpret_cast<u64>(from), reinterpret_cast<u64>(to));
    Rebase(reinterpret_cast<u64>(&data->field_0x58), current, to);

    Resolve(reinterpret_cast<u64>(&data->field_0x60), from, current);
    if (data->field_0x60)
        fn_71001aa9dc(owner, data->field_0x60, reinterpret_cast<u64>(from), reinterpret_cast<u64>(to));
    Rebase(reinterpret_cast<u64>(&data->field_0x60), current, to);

    RelocateTrack(data->field_0x68, current, from, to);
    RelocateTrack(data->field_0x70, current, from, to);
    RelocateTrack(data->field_0x78, current, from, to);
    RelocateTrack(data->field_0x80, current, from, to);
    RelocateTrack(data->field_0x88, current, from, to);
}
