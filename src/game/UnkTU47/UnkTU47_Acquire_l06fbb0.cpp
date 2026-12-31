// UnkTU47 (tools/tu_map.py unit 47, next to the rumble players): the player of a key: the one the
// dictionary already holds, or else the first of the sixteen players not in use, recorded under the
// key and put back to its defaults (fn_71000709bc); null when all are in use.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "types.h"

using base::global::CRntSmallDictionary;

struct UnkRumbleDefaults_A1_b73;
void fn_71000709bc(UnkRumbleDefaults_A1_b73* self);

struct UnkRumbleSlot_l06fbb0 {
    u8 pad_0x0[0x1a5];
    u8 in_use;  // 0x1a5
    u8 pad_0x1a6[0x2a];
};
static_assert(sizeof(UnkRumbleSlot_l06fbb0) == 0x1d0, "UnkRumbleSlot_l06fbb0 layout");

struct UnkRumbleOwner_l06fbb0 {
    u8 pad_0x0[0x3a0];
    UnkRumbleSlot_l06fbb0 slots[16];                                     // 0x3a0
    CRntSmallDictionary<const void*, UnkRumbleSlot_l06fbb0*> by_key;  // 0x20a0
};
static_assert(__builtin_offsetof(UnkRumbleOwner_l06fbb0, by_key) == 0x20a0, "layout");

typedef CRntSmallDictionary<const void*, UnkRumbleSlot_l06fbb0*> UnkRumbleSlotMap_l06fbb0;

// Whether the map holds the key.
static inline bool Has(UnkRumbleSlotMap_l06fbb0& map, const void* key) {
    return map.Find(key) != map.End();
}

// The value under the key; the one past the last when it is missing.
static inline UnkRumbleSlot_l06fbb0* At(UnkRumbleSlotMap_l06fbb0& map, const void* key) {
    u64 i = 0;
    while (i < map.count && map.keys[i] != key)
        ++i;
    return map.values[i];
}

// Adds the entry at the end, growing the map when it is full.
static inline void Append(UnkRumbleSlotMap_l06fbb0& map, const void* key, UnkRumbleSlot_l06fbb0* slot) {
    if (map.count == map.capacity)
        map.Grow(map.count + map.step);
    map.keys[map.count] = key;
    map.values[map.count] = slot;
    ++map.count;
}

// The first player not in use, or null.
static inline UnkRumbleSlot_l06fbb0* FreeSlot(UnkRumbleOwner_l06fbb0* self) {
    for (UnkRumbleSlot_l06fbb0& slot : self->slots) {
        if (!slot.in_use)
            return &slot;
    }
    return nullptr;
}

// CLEANUP(steering): barrier: gives the found path its own return, with the value loaded straight into x0
UnkRumbleSlot_l06fbb0* fn_710006fbb0(UnkRumbleOwner_l06fbb0* self, const void* key) {
    if (Has(self->by_key, key)) {
        UnkRumbleSlot_l06fbb0* found = At(self->by_key, key);
        // Keeps this way out a return of its own.
        asm("" : "+r"(found));
        return found;
    }

    UnkRumbleSlot_l06fbb0* slot = FreeSlot(self);
    if (slot) {
        Append(self->by_key, key, slot);
        fn_71000709bc(reinterpret_cast<UnkRumbleDefaults_A1_b73*>(slot));
    }
    return slot;
}
