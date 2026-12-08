// Unit 2645 (tools/tu_map.py): plays a sound file at a position through a sound player unless the
// player already holds a sound for that path, with a sound description kept in a static. Names and
// layouts are placeholders.
#include "base/UnkAtExit.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/snd/SoundHandle.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkPlayerSound_l01f3d4 {
    u8 pad_0x0[0x10];
};

// The player's sounds, keyed by their path's key.
struct UnkSoundPlayer_l01f3d4 {
    u8 pad_0x0[0x10];
    UnkPlayerSound_l01f3d4* sounds;  // 0x10
    u64* keys;                       // 0x18
    u32 count;                       // 0x20

    UnkPlayerSound_l01f3d4* Find(u64 key) {
        u64 n = count;
        for (u64 i = 0; i != n; ++i) {
            if (keys[i] == key)
                return &sounds[i];
        }
        return &sounds[n];
    }
};

base::snd::SoundHandle fn_710101f154(void* player, const u32* params);

void fn_710101f3d4(void* fx, const CFilePathStrId* id, const f32* position, bool a, u32 mode, f32 c, f32 d, f32 e,
                   f32 f, f32 g) {
    UnkSoundPlayer_l01f3d4* player = static_cast<UnkSoundPlayer_l01f3d4*>(fx);
    if (player->Find(id->data->Key()) != &player->sounds[player->count])
        return;
    static UnkSoundDesc s_desc;
    s_desc.kind.field_0x0 = 0;
    s_desc.position[0] = position[0];
    s_desc.position[1] = position[1];
    s_desc.position[2] = position[2];
    s_desc.field_0x6d = true;
    s_desc.field_0x3c = d;
    s_desc.field_0x40 = e;
    s_desc.path = *id;
    s_desc.field_0x38 = c;
    s_desc.field_0x44 = f;
    s_desc.field_0x6c = a;
    s_desc.field_0x4c = g;
    s_desc.kind.field_0x4 = mode;
    fn_710101f154(player, &s_desc.kind.field_0x0);
}
