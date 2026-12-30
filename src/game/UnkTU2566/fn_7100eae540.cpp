// Unit 2566 (tools/tu_map.py; hint CMinimapManager::CTunableMinimapManager): the copy assignment of the keyed
// array of 0x118-byte records and their u32 keys: the records destroyed, the capacity set to the other's
// count, the records copied one by one and the keys as a block.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include <string.h>

#include "game/UnkRecord118_leae14c.h"
#include "game/UnkTU2566.h"
#include "types.h"

// As src/game/CMinimapManager/CTunableMinimapManager_Reserve118_b49.cpp and
// src/game_aca57c/fn_7100eae77c.cpp define them.
struct UnkKeyed118Array_b49;
struct UnkRecord118Table;
void fn_7100eae77c(UnkRecord118Table* self);

// The records and their keys in parallel arrays, with one count and capacity.
struct UnkKeyed118_leae540 {
    UnkRecord118_leae14c* records;
    u32* keys;
    u32 count;
    u32 capacity;
};

UnkKeyed118_leae540* fn_7100eae540(UnkKeyed118_leae540* self, const UnkKeyed118_leae540* other) {
    if (self == other)
        return self;
    if (self->records) {
        for (u64 i = 0; i < self->count; ++i)
            fn_7100ea7034(reinterpret_cast<UnkRecord118*>(&self->records[i]));
    }
    self->count = 0;
    if (other->count != self->capacity) {
        fn_7100eae77c(reinterpret_cast<UnkRecord118Table*>(self));
        fn_7100eae334(reinterpret_cast<UnkKeyed118Array_b49*>(self), other->count);
    }
    self->count = other->count;
    for (u64 i = 0; i < self->count; ++i) {
        UnkRecord118_leae14c* record = &self->records[i];
        new (record) UnkRecord118_leae14c(other->records[i]);
    }
    memcpy(self->keys, other->keys, (u64)other->count * sizeof(u32));
    self->count = other->count;
    return self;
}
