// sound::SGUISoundEventsSelector's unit (tools/tu_map.py unit 2625): plays a sound file through the GUI
// sound player, unless a sound is already kept for that path, whose handle it returns then.
// Names and layouts are placeholders.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/snd/SoundHandle.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkKeptSound_lfc8dec {
    base::snd::SoundHandle handle;
    u8 pad_0x10[0x10];
};

// Sounds kept by their path's key: parallel arrays of values and keys.
struct UnkSoundPlayer_lfc8dec {
    u8 pad_0x0[0x10];
    UnkKeptSound_lfc8dec* values;  // 0x10
    u64* keys;                     // 0x18
    u32 count;                     // 0x20

    // The value kept under `key`, or the end of the values when there is none.
    UnkKeptSound_lfc8dec* Find(u64 key) {
        for (u64 i = 0; i != count; ++i) {
            if (keys[i] == key)
                return &values[i];
        }
        return &values[count];
    }
    // The index of `key`, or the count when it is not kept.
    u64 IndexOf(u64 key) const {
        u64 i = 0;
        while (i < count && keys[i] != key)
            ++i;
        return i;
    }
    UnkKeptSound_lfc8dec& operator[](u64 key) { return values[IndexOf(key)]; }
};

base::snd::SoundHandle fn_7100fca8cc(void* player, const u32* params);

base::snd::SoundHandle fn_7100fc8dec(UnkSoundPlayer_lfc8dec* self, const CFilePathStrId* path, bool flag,
                                     bool flag2, f32 a, f32 b, f32 c) {
    u64 key = path->data->Key();
    if (self->Find(key) != &self->values[self->count])
        return (*self)[key].handle;

    static UnkSoundDesc s_desc;
    s_desc.kind.field_0x0 = 4;
    s_desc.path = *path;
    s_desc.field_0x38 = a;
    s_desc.field_0x44 = b;
    s_desc.field_0x6c = flag;
    s_desc.field_0x4c = c;
    s_desc.field_0x6d = false;
    s_desc.field_0x6e = flag2;
    return fn_7100fca8cc(self, reinterpret_cast<const u32*>(&s_desc));
}
