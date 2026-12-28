// From unit 2544 of tools/tu_map.py (CBossRushManager's unit, CBossRushSurvivalConfiguration by hint):
// appends a u32 value under a u32 key to a keyed array (values at +0x0, keys at +0x8, count +0x10,
// capacity +0x14, step +0x18, allocation flags +0x1c, allocator +0x20), growing both arrays by the
// step when full (copied bitwise), and returns the new value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "types.h"

using UnkKeyedWords = base::global::CRntSmallDictionary<u32, u32>;

u32* fn_7100dd0b9c(UnkKeyedWords* self, const u32* key, const u32* value) {
    if (self->count == self->capacity)
        self->Grow(self->step + self->count);
    u32* key_slot = &self->keys[self->count];
    *key_slot = *key;
    // Copied as a block (the original reloads the array after it).
    __builtin_memcpy(&self->values[self->count], value, sizeof(u32));
    u32 count = self->count + 1;
    u32* data = self->values;
    self->count = count;
    // The last value (the first when the count wrapped to zero).
    return count ? data + count - 1 : data;
}
