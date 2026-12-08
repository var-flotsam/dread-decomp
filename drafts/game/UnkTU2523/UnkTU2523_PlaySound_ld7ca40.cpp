// Unit 2523 (CEntity's sound helpers): reads a sound's path, four settings and a flag from a stream and
// plays it on the entity's sound player, when it has one. Names and layouts are placeholders.
// Target file: src/game/UnkTU2523/UnkTU2523_PlaySound_ld7ca40.cpp (best 89.1%, attempt 2).
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkTU56.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkSoundPlayer_ld7ca40;

struct UnkSoundEntity_ld7ca40 {
    u8 pad_0x0[0x2b8];
    UnkSoundPlayer_ld7ca40* sound_player;  // 0x2b8
};

void fn_710071a8d0(UnkSoundPlayer_ld7ca40* player, UnkSoundDesc* desc, const CStrId* name, bool flag, bool arg4,
                   bool arg5);

bool fn_7100d7ca40(char* entity_data, const void* stream) {
    UnkSoundEntity_ld7ca40* entity = reinterpret_cast<UnkSoundEntity_ld7ca40*>(entity_data);
    f32 setting_0x38;
    f32 setting_0x3c;
    char path[128];
    f32 setting_0x40;
    f32 setting_0x44;
    bool flag;
    CRntFile_ReadFormat(const_cast<void*>(stream), "sffffb", path, &setting_0x38, &setting_0x3c, &setting_0x40,
                        &setting_0x44, &flag);

    static UnkSoundDesc s_desc;
    s_desc.kind.field_0x0 = 0;
    s_desc.path = CFilePathStrId(path, true);
    s_desc.field_0x6d = true;
    s_desc.field_0x40 = setting_0x40;
    s_desc.field_0x44 = setting_0x44;
    s_desc.field_0x38 = setting_0x38;
    s_desc.field_0x3c = setting_0x3c;
    if (entity->sound_player)
        fn_710071a8d0(entity->sound_player, &s_desc, &CStrId::Empty(), flag, true, true);
    return true;
}
