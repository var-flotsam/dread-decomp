// Unit 2645: plays a sound file through a sound player unless the player already holds a sound for
// that path, with a sound description kept in a static.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "base/snd/SoundHandle.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkSoundPlayer_l01eee8 {
    u8 pad_0x0[0x10];
    // The player's sounds, keyed by their path's key.
    base::global::CRntSmallDictionary<u64, base::snd::SoundHandle> sounds;  // 0x10
};

base::snd::SoundHandle fn_710101f154(void* player, const u32* params);

// Statics of this TU that aren't reconstructed: padding that puts the description at
// its original offset in the TU's merged globals (see layout_gap in gen_reflection.py).
namespace {
alignas(8) char unk_statics_0[0x68];
char unk_statics_anchor;
}  // namespace
void refl_UnkStaticsUse_710101eee8(void** out) {
    out[0] = unk_statics_0;
    out[1] = &unk_statics_anchor;
}

// CLEANUP(steering): padding: the unit's unwritten statics between this function's guard and description
// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710101eee8(void* self, const CFilePathStrId* path, bool flag, u32 mode, f32 a, f32 b, f32 c) {
    UnkSoundPlayer_l01eee8* player = static_cast<UnkSoundPlayer_l01eee8*>(self);
    if (player->sounds.Find(path->data->Key()) != player->sounds.End())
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
