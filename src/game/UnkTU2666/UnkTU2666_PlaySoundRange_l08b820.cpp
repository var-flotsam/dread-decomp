// Unit 2666 (Lua bindings): plays the sound file named by argument 1 on the entity named by
// argument 2, with two values (arguments 3 and 4) set in a shared set of play parameters.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2677.h"
#include "base/snd/SoundHandle.h"
#include "types.h"
#include "../../game_aca57c/UnkBufferString.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkTU2523.h"
#include "game/sound/UnkSoundDesc.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;
using base::global::StringPoolEntry;
using base::global::StringPool;
using base::global::StrIdBase;


struct UnkEntityWithSound;

// A string id built from a string's text (fn_7100000850), released when it goes.
struct UnkTextId_l08b820 {
    StringPoolEntry* data;

    explicit UnkTextId_l08b820(const CRntString& text) {
        CStrId_ConstructFromRntString(reinterpret_cast<StrIdBase*>(this), text, true);
    }
    ~UnkTextId_l08b820() {
        if (StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                if (--data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

// The entity with that name's hash.
inline UnkWeakTarget* FindEntity(UnkGameManager* manager, const UnkTextId_l08b820& name) {
    u64 key;
    alignas(8) u32 flags;
    u32 flags_value = g_unk_71727bebb8;
    key = name.data->Key();
    flags = flags_value;
    return fn_7100debbc8(manager, &key, &flags);
}

namespace {
alignas(8) char unk_statics_0[0x18];
alignas(8) char unk_statics_1[0x68];
alignas(8) char unk_statics_2[0x68];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten 0xe8 bytes of statics between the params' guard and the params
void refl_UnkStaticsUse_710108b820(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = &unk_statics_anchor;
}

// CLEANUP(steering): padding: the unit's unwritten 0xe8 bytes of statics between the params' guard and the params
s32 fn_710108b820(lua_State* L) {
    const char* file;
    const char* entity_name;
    f32 value_0x38;
    f32 value_0x44;
    if (!fn_71010c0270(L, "ssff", &file, &entity_name, &value_0x38, &value_0x44))
        return 0;
    UnkBufferString<0x80, g_unk_7101a1b750> name(entity_name);
    UnkWeakTarget* entity = FindEntity(g_unk_7101d47310, UnkTextId_l08b820(*name.Str()));
    if (entity) {
        static UnkSoundDesc s_params;
        s_params.kind.field_0x0 = 4;
        s_params.path = CFilePathStrId(file, true);
        s_params.field_0x6d = true;
        s_params.field_0x38 = value_0x38;
        s_params.field_0x3c = 2.0f;
        s_params.field_0x40 = 1.0f;
        s_params.field_0x44 = value_0x44;
        fn_7100d7c374(reinterpret_cast<UnkEntityWithSound*>(entity), &s_params, &g_empty_str_id, false,
                      false, true);
    }
    return 0;
}
