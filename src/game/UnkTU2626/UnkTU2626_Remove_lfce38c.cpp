// Unit 2626: removes the entry holding the given sound from a keyed sound-handle table, moving the last
// entry into its place.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "game/UnkSoundHandleTable.h"
#include "types.h"

struct UnkKeyedSounds_lfce38c;

// The place of `key` among the keys, or their end on a miss.
static inline u64* FindKey(UnkSoundHandleTable* table, u64 key) {
    for (u32 i = 0; i < table->count; ++i) {
        if (table->keys[i] == key)
            return &table->keys[i];
    }
    return table->keys + table->count;
}

static inline void Remove(UnkSoundHandleTable* table, u64 key) {
    u64* found = FindKey(table, key);
    if (found != table->keys + table->count)
        table->EraseAt(static_cast<u32>(found - table->keys));
}

void fn_7100fce38c(UnkKeyedSounds_lfce38c* sounds, UnkSound* sound) {
    auto* self = reinterpret_cast<UnkSoundHandleTable*>(sounds);
    if (!sound)
        return;
    for (auto it = self->begin(); it.handle != self->end().handle; ++it.handle) {
        if ((*it).Get() == sound) {
            Remove(self, self->keys[static_cast<u32>(it.handle - self->handles)]);
            return;
        }
    }
}
