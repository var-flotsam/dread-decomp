// The CActionInstance unit (tools/tu_map.py unit 2206, by its reflected class): a lookup of the
// entries filed under a key, first in an override set and then in the defaults (fn_7100c97868).
// Which objects these are is inferred from the code only; names and layouts are placeholders.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTimelineRun.h"
#include "types.h"

// A vector of entries (pointer and count).
struct UnkActionEntries {
    UnkTimelineEntry_ovb0044** data;
    u32 count;

    // The run of consecutive entries filed under `key`; empty when there is none.
    UnkTimelineRun_ovb0044 Find(u64 key) {
        return fn_710006b990(reinterpret_cast<UnkTimelineEntries_ovb0044*>(this), key);
    }
};

struct UnkActionDefaults {
    u8 pad_0x0[0x170];
    UnkActionEntries entries;
};
struct UnkActionOverrides {
    u8 pad_0x0[0xf8];
    UnkActionEntries entries;
};
struct UnkActionSet {
    u8 pad_0x0[0x10];
    UnkActionDefaults* defaults;
    u8 pad_0x18[0x98];
    UnkActionOverrides* overrides;
};

// The default entries under `key`, or none when the overrides (if any) have entries under it.
UnkTimelineRun_ovb0044 fn_7100c97868(UnkActionSet* self, u64 key) {
    UnkTimelineRun_ovb0044 range = self->overrides ? self->overrides->entries.Find(key) : UnkTimelineRun_ovb0044();
    if (range.count)
        return UnkTimelineRun_ovb0044();
    return self->defaults->entries.Find(key);
}
