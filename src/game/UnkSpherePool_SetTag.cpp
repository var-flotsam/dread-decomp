// Unit 270 (tools/tu_map.py), beside src/game/UnkSpherePool.cpp: sets the word +0xdc of a pool entry
// when `entry` lies inside the pool's 25000 entries (from +0x30d48, 0xe0 bytes each) and the pool's
// word at +0x5e9b74 is set.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkSpherePoolTagEntry {
    u8 pad_0x0[0xdc];
    s32 tag;  // 0xdc
};
static_assert(sizeof(UnkSpherePoolTagEntry) == 0xe0, "pool entry stride");

struct UnkSpherePoolTags {
    u8 pad_0x0[0x30d48];
    UnkSpherePoolTagEntry entries[25000];  // 0x30d48
    u8 pad_0x588048[0x5e9b74 - 0x588048];
    u32 active;  // 0x5e9b74
};

void fn_71001ebb34(UnkSpherePoolTags* self, UnkSpherePoolTagEntry* entry, s32 tag) {
    if (entry != nullptr) {
        UnkSpherePoolTagEntry* begin = self->entries;
        UnkSpherePoolTagEntry* end = begin + 25000;
        if (begin <= entry && entry < end) {
            if (self->active != 0) {
                entry->tag = tag;
            }
        }
    }
}
