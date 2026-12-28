// CPositionalSoundComponent's unit (tools/tu_map.py unit 2711): plays a positional sound from the given
// path at the owner's position with the component's distance and volume settings.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/snd/CSoundSystem.h"
#include "base/snd/SoundHandle.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU101.h"
#include "game/UnkTU23.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::global::CFilePathStrId;

// The owner's transform: a 3x4 matrix whose last column is the position.
struct UnkPositionalSoundOwner_l14c618 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
};

struct UnkPositionalSoundComponent_l14c618 {
    u8 pad_0x0[0x30];
    UnkPositionalSoundOwner_l14c618* owner;  // 0x30
    u8 pad_0x38[0x38];
    f32 min_distance;  // 0x70
    f32 max_distance;  // 0x74
    u8 pad_0x78[0x4];
    f32 volume;  // 0x7c
    f32 pitch;   // 0x80
    u8 pad_0x84[0x34];
    f32 field_0xb8;  // 0xb8
};
static_assert(__builtin_offsetof(UnkPositionalSoundComponent_l14c618, field_0xb8) == 0xb8, "layout");

base::snd::SoundHandle fn_710114c618(UnkPositionalSoundComponent_l14c618* self, const CFilePathStrId& path,
                                     bool flag) {
    if (fn_7100df5c94(g_unk_7101d47310))
        return g_unk_7108b6c460;
    if (path.data == &g_file_path_pool->empty)
        return {nullptr, -1};

    static UnkSoundDesc s_desc;
    s_desc.kind.field_0x0 = 5;
    s_desc.path = path;
    const UnkPositionalSoundOwner_l14c618* owner = self->owner;
    f32 x = owner->x;
    f32 y = owner->y;
    f32 z = owner->z;
    s_desc.field_0x6d = true;
    s_desc.position[0] = x;
    s_desc.position[1] = y;
    s_desc.position[2] = z;
    s_desc.field_0x38 = self->volume;
    s_desc.field_0x3c = self->min_distance;
    s_desc.field_0x40 = self->max_distance;
    s_desc.field_0x44 = self->pitch;
    s_desc.field_0x6c = flag;
    s_desc.field_0x4c = self->field_0xb8;
    return fn_71001080b0(g_unk_7101d4d820, reinterpret_cast<const UnkSoundRequest_b50*>(&s_desc));
}
