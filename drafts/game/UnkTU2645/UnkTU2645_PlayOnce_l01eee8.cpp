// Unit 2645 (tools/tu_map.py): plays a sound file through a sound player unless the player already holds
// a sound for that path, with a sound description kept in a static. Names and layouts are placeholders.
#include "base/UnkAtExit.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/snd/SoundHandle.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkPlayerSound_l01eee8 {
    u8 pad_0x0[0x10];
};

// The player's sounds, keyed by their path's key.
struct UnkSoundPlayer_l01eee8 {
    u8 pad_0x0[0x10];
    UnkPlayerSound_l01eee8* sounds;  // 0x10
    u64* keys;                       // 0x18
    u32 count;                       // 0x20

    UnkPlayerSound_l01eee8* Find(u64 key) {
        u64 n = count;
        for (u64 i = 0; i != n; ++i) {
            if (keys[i] == key)
                return &sounds[i];
        }
        return &sounds[n];
    }
};

base::snd::SoundHandle fn_710101f154(void* player, const u32* params);

void fn_710101eee8(void* self, const CFilePathStrId* path, bool flag, u32 mode, f32 a, f32 b, f32 c) {
    UnkSoundPlayer_l01eee8* player = static_cast<UnkSoundPlayer_l01eee8*>(self);
    if (player->Find(path->data->Key()) != &player->sounds[player->count])
        return;
    static UnkSoundDesc s_desc;
    s_desc.kind.field_0x0 = 0;
    s_desc.path = *path;
    s_desc.field_0x38 = a;
    s_desc.field_0x44 = b;
    s_desc.field_0x6c = flag;
    s_desc.field_0x4c = c;
    s_desc.kind.field_0x4 = mode;
    fn_710101f154(player, &s_desc.kind.field_0x0);
}
