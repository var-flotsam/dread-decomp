// Unit 2645: plays a sound file at a position through a sound player unless the player already holds
// a sound for that path, with a sound description kept in a static.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/snd/SoundHandle.h"
#include "game/UnkTU2645.h"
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
        for (u64 i = 0; i != count; ++i) {
            if (keys[i] == key)
                return &sounds[i];
        }
        return &sounds[count];
    }
};

// Statics of this TU that aren't reconstructed: padding that puts the descriptors at
// their original offsets in the TU's merged globals (see layout_gap in gen_reflection.py).
namespace {
alignas(8) char unk_statics_0[0x68];
alignas(8) char unk_statics_1[0x68];
char unk_statics_anchor;
}  // namespace
void refl_UnkStaticsUse_710101f3d4(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = &unk_statics_anchor;
}

// CLEANUP(steering): padding: the unit's unwritten statics between this function's guard and description
// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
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
