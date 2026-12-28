// Unit 2666 Lua binding: plays a sound (a file path) on the entity named by the second argument, with
// four float parameters, through one function-local set of sound parameters.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/snd/SoundHandle.h"
#include "game/UnkGameManager.h"
#include "game/UnkLuaStrData.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2677.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

// Statics of this TU that aren't reconstructed: padding that puts the sound parameters at their original
// offset from their guard in the TU's merged globals.
namespace {
alignas(8) char unk_statics_0[0x48];
alignas(8) char unk_statics_1[0x48];
alignas(8) char unk_statics_2[0x48];
alignas(8) char unk_statics_3[0x48];
alignas(8) char unk_statics_4[0x40];
alignas(8) char unk_statics_5[0x40];
alignas(8) char unk_statics_6[0x40];
alignas(8) char unk_statics_7[0x40];
char unk_statics_anchor;
}  // namespace
void refl_UnkStaticsUse_710108c4d0(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = unk_statics_3;
    out[4] = unk_statics_4;
    out[5] = unk_statics_5;
    out[6] = unk_statics_6;
    out[7] = unk_statics_7;
    out[8] = &unk_statics_anchor;
}

// The entity registered under the given name in the game manager, looked up with the given flags.
static inline void* FindEntity(UnkGameManager* manager, const CStrId& id, u32 flags_value) {
    u64 hash;
    alignas(8) u32 flags;
    u32 k = flags_value;
    u64 h = reinterpret_cast<UnkLuaStrData*>(id.data)->hash;
    hash = h;
    flags = k;
    return fn_7100debbc8(manager, &hash, &flags);
}

// CLEANUP(steering): padding: the unit's statics between this function's guard and its sound parameters
s32 fn_710108c4d0(lua_State* L) {
    const char* path_name;
    const char* entity_name;
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    if (fn_71010c0270(L, "ssffff", &path_name, &entity_name, &a, &b, &c, &d)) {
        UnkGameManager* manager = g_unk_7101d47310;
        void* entity;
        {
            CStrId id(entity_name, true);
            entity = FindEntity(manager, id, g_unk_71727bebb8);
        }
        if (entity) {
            static UnkSoundDesc s_params asm("g_unk_7172a01bd8");
            s_params.kind.field_0x0 = 0;
            s_params.path = CFilePathStrId(path_name, true);
            s_params.field_0x6d = true;
            s_params.field_0x38 = a;
            s_params.field_0x3c = b;
            s_params.field_0x40 = c;
            s_params.field_0x44 = d;
            fn_7100d7c374(reinterpret_cast<UnkEntityWithSound*>(entity), &s_params, &g_empty_str_id, false, false,
                          true);
        }
    }
    return 0;
}
