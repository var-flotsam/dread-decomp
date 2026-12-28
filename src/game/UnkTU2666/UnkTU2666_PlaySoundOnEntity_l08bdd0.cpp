// Unit 2666 Lua binding: plays a sound (a file path) on the entity named by the second argument, with
// two float parameters and a flag (true by default), through one function-local set of sound
// parameters.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2677.h"
#include "game/sound/UnkSoundDesc.h"
#include "base/snd/SoundHandle.h"
#include "types.h"
#include "game/UnkTU2523.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct lua_State;
struct UnkWeakTarget;
struct UnkEntityWithSound;

struct UnkNamedKey_b0163 {
    u8 pad_0x0[0x30];
    u64 hash;  // 0x30
};


// The entity registered under the given name in the game manager, looked up with the given flags.
static inline UnkWeakTarget* FindEntity(UnkGameManager* manager, const CStrId& id, u32 flags_value) {
    u64 hash;
    alignas(8) u32 flags;
    u32 k = flags_value;
    u64 h = reinterpret_cast<UnkNamedKey_b0163*>(id.data)->hash;
    hash = h;
    flags = k;
    return fn_7100debbc8(manager, &hash, &flags);
}

namespace {
alignas(8) char unk_statics_0[0x58];
alignas(8) char unk_statics_1[0x58];
alignas(8) char unk_statics_2[0x58];
alignas(8) char unk_statics_3[0x58];
alignas(8) char unk_statics_4[0x58];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten 0x1b8 bytes of statics between the params' guard and the params
void refl_UnkStaticsUse_710108bdd0(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = unk_statics_3;
    out[4] = unk_statics_4;
    out[5] = &unk_statics_anchor;
}

// CLEANUP(steering): padding: the unit's unwritten 0x1b8 bytes of statics between the params' guard and the params
s32 fn_710108bdd0(lua_State* L) {
    const char* path_name;
    const char* entity_name;
    f32 a;
    f32 b;
    bool flag = true;
    if (!fn_71010c0270(L, "ssffb", &path_name, &entity_name, &a, &b, &flag))
        return 0;
    UnkGameManager* manager = g_unk_7101d47310;
    UnkWeakTarget* entity;
    {
        CStrId id(entity_name, true);
        entity = FindEntity(manager, id, g_unk_71727bebb8);
    }
    if (!entity)
        return 0;
    static UnkSoundDesc s_params;
    s_params.kind.field_0x0 = 4;
    s_params.path = CFilePathStrId(path_name, true);
    s_params.field_0x38 = a;
    s_params.field_0x3c = 2.0f;
    s_params.field_0x40 = 1.0f;
    s_params.field_0x44 = b;
    s_params.field_0x6c = true;
    s_params.field_0x6d = true;
    fn_7100d7c374(reinterpret_cast<UnkEntityWithSound*>(entity), &s_params, &g_empty_str_id, flag,
                  true, true);
    return 0;
}
