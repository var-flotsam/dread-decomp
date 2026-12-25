// sound::SGUISoundEventsSelector's unit (tools/tu_map.py unit 2625): plays a sound file through the GUI
// sound player, unless a sound is already kept for that path, whose handle it returns then.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/snd/SoundHandle.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::global::CFilePathStrId;

// A sound kept.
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
        for (u32 i = 0; i < count; i++)
            if (keys[i] == key)
                return &values[i];
        return &values[count];
    }

    bool Contains(u64 key) { return Find(key) != &values[count]; }

    // The key's place in the arrays, or the count.
    u64 IndexOf(u64 key) const {
        for (u64 i = 0; i < count; i++)
            if (keys[i] == key)
                return i;
        return count;
    }

    UnkKeptSound_lfc8dec& Get(u64 key) { return values[IndexOf(key)]; }
};

base::snd::SoundHandle fn_7100fca8cc(void* player, const u32* params);

// Statics of this TU that aren't reconstructed: padding that puts the description at
// its original offset in the TU's merged globals (see layout_gap in gen_reflection.py).
namespace {
alignas(8) char unk_statics_0[0x70];
char unk_statics_anchor;
}  // namespace
void refl_UnkStaticsUse_7100fc8dec(void** out) {
    out[0] = unk_statics_0;
    out[1] = &unk_statics_anchor;
}

// CLEANUP(steering): padding: the unit's unwritten statics between this function's guard and description
base::snd::SoundHandle fn_7100fc8dec(void* self, const CFilePathStrId* path, bool flag, bool rumble, f32 a, f32 b,
                                     f32 c) {
    UnkSoundPlayer_lfc8dec* player = static_cast<UnkSoundPlayer_lfc8dec*>(self);
    u64 key = path->data->Key();
    if (player->Contains(key))
        return player->Get(key).handle;

    static UnkSoundDesc s_desc;
    s_desc.kind.field_0x0 = 4;
    s_desc.path = *path;
    s_desc.field_0x38 = a;
    s_desc.field_0x44 = b;
    s_desc.field_0x6c = flag;
    s_desc.field_0x4c = c;
    s_desc.field_0x6d = false;
    s_desc.field_0x6e = rumble;
    return fn_7100fca8cc(player, &s_desc.kind.field_0x0);
}
