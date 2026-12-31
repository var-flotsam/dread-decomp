// Unit 2523 (CEntity's sound helpers): reads a sound's path, four settings and a flag from a stream and
// plays it on the entity's sound player, when it has one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/snd/SoundHandle.h"
#include "game/UnkTU56.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkEntitySoundComponent;

struct UnkSoundEntity_ld7ca40 {
    u8 pad_0x0[0x2b8];
    UnkEntitySoundComponent* sound_player;  // 0x2b8
};

base::snd::SoundHandle fn_710071a8d0(UnkEntitySoundComponent* self, void* a, void* b, bool c, bool d, bool e);

// Statics of this TU that aren't reconstructed: padding that puts the descriptor at its original offset.
namespace {
alignas(8) char unk_statics_0[0x10];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten 16 bytes of statics before the descriptor
void refl_UnkStaticsUse_7100d7ca40(void** out) {
    out[0] = unk_statics_0;
    out[1] = &unk_statics_anchor;
}

// CLEANUP(steering): padding: the unit's unwritten 16 bytes of statics before the descriptor
bool fn_7100d7ca40(char* entity_data, const void* stream) {
    UnkSoundEntity_ld7ca40* entity = reinterpret_cast<UnkSoundEntity_ld7ca40*>(entity_data);
    f32 setting_0x38;
    f32 setting_0x3c;
    char path[128];
    f32 setting_0x40;
    f32 setting_0x44;
    bool flag;
    CRntFile_ReadFormat(static_cast<base::global::CRntFile*>(const_cast<void*>(stream)), "sffffb", path, &setting_0x38, &setting_0x3c, &setting_0x40,
                        &setting_0x44, &flag);

    static UnkSoundDesc s_desc;
    s_desc.kind.field_0x0 = 0;
    s_desc.path = CFilePathStrId(path, true);
    s_desc.field_0x6d = true;
    s_desc.field_0x38 = setting_0x38;
    s_desc.field_0x44 = setting_0x44;
    s_desc.field_0x40 = setting_0x40;
    s_desc.field_0x3c = setting_0x3c;
    if (entity->sound_player)
        fn_710071a8d0(entity->sound_player, &s_desc, const_cast<CStrId*>(&CStrId::Empty()), flag, true, true);
    return true;
}
