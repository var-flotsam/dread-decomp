// Unit 2666 (Lua bindings): plays the sound file named by argument 6 on the entity named by
// argument 1 with six values set in a shared set of play parameters, and returns the file name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2677.h"
#include "base/snd/SoundHandle.h"
#include "types.h"
#include "game/UnkTU2523.h"
#include "game/sound/UnkSoundDesc.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkEntityWithSound;

// The entity with that name.
inline UnkWeakTarget* FindEntity(UnkGameManager* manager, const CStrId& name) {
    u64 key;
    alignas(8) u32 flags;
    u32 flags_value = g_unk_71727bebb8;
    key = name.data->Key();
    flags = flags_value;
    return fn_7100debbc8(manager, &key, &flags);
}

namespace {
alignas(8) char unk_statics_0[0x48];
alignas(8) char unk_statics_1[0x60];
alignas(8) char unk_statics_2[0x60];
alignas(8) char unk_statics_3[0x60];
alignas(8) char unk_statics_4[0x60];
alignas(8) char unk_statics_5[0x60];
alignas(8) char unk_statics_6[0x60];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten 0x288 bytes of statics between the params' guard and the params
void refl_UnkStaticsUse_710108da80(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = unk_statics_3;
    out[4] = unk_statics_4;
    out[5] = unk_statics_5;
    out[6] = unk_statics_6;
    out[7] = &unk_statics_anchor;
}

// CLEANUP(steering): padding: the unit's unwritten 0x288 bytes of statics between the params' guard and the params
s32 fn_710108da80(lua_State* L) {
    const char* entity_name;
    const char* file;
    const char* event_name;
    f32 value_0x38;
    f32 value_0x44;
    f32 value_0x3c;
    f32 value_0x40;
    f32 value_0x4c;
    f32 value_0x50;
    bool flag;
    if (!fn_71010c0270(L, "sffffssbff", &entity_name, &value_0x38, &value_0x44, &value_0x3c, &value_0x40,
                       &file, &event_name, &flag, &value_0x4c, &value_0x50))
        return 0;
    UnkWeakTarget* entity = FindEntity(g_unk_7101d47310, CStrId(entity_name, true));
    if (!entity)
        return 0;
    static UnkSoundDesc s_params;
    s_params.kind.field_0x0 = 0;
    s_params.path = CFilePathStrId(file, true);
    s_params.field_0x6d = true;
    s_params.field_0x38 = value_0x38;
    s_params.field_0x3c = value_0x3c;
    s_params.field_0x40 = value_0x40;
    s_params.field_0x44 = value_0x44;
    s_params.field_0x4c = value_0x4c;
    s_params.field_0x50 = value_0x50;
    {
        CStrId event(event_name, true);
        fn_7100d7c374(reinterpret_cast<UnkEntityWithSound*>(entity), &s_params, &event, flag, true, true);
    }
    return fn_71010c0b40(L, "s", file);
}
