// Unit 2666 (Lua bindings): plays the sound file named by argument 1 on the entity named by argument 2, with
// four values (arguments 3 to 6) and an optional sound kind by name (argument 7; the id table's default
// otherwise) set in a shared set of play parameters.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU102.h"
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

// A string id built from a text or copied from another id, released when it goes.
struct UnkTextId_l08b410 {
    StringPoolEntry* data;

    explicit UnkTextId_l08b410(const CRntString& text) {
        CStrId_ConstructFromRntString(reinterpret_cast<StrIdBase*>(this), text, true);
    }
    explicit UnkTextId_l08b410(const char* text) { new (this) StrIdBase(text, true); }
    explicit UnkTextId_l08b410(const CStrId& other) : data(other.data) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    ~UnkTextId_l08b410() {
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

    // The id's text, counting the read.
    const char* Text() const {
        ++data->reads;
        return data->string.data ? data->string.data : g_empty_text;
    }
};

// The entity with that name's hash.
// CLEANUP(steering): padding: the unit's unwritten 0x80 bytes of statics between the params' guard and the params
inline UnkWeakTarget* FindEntity(UnkGameManager* manager, const UnkTextId_l08b410& name) {
    u64 key;
    alignas(8) u32 flags;
    u32 flags_value = g_unk_71727bebb8;
    key = name.data->Key();
    flags = flags_value;
    return fn_7100debbc8(manager, &key, &flags);
}

namespace {
alignas(8) char unk_statics_0[0x40];
alignas(8) char unk_statics_1[0x40];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten 0x80 bytes of statics between the params' guard and the params
void refl_UnkStaticsUse_710108b410(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = &unk_statics_anchor;
}

// CLEANUP(steering): padding: the unit's unwritten 0x80 bytes of statics between the params' guard and the params
s32 fn_710108b410(lua_State* L) {
    const char* file = nullptr;
    const char* entity_name = nullptr;
    const char* kind_name = nullptr;
    f32 value_0x38;
    f32 value_0x3c;
    f32 value_0x40;
    f32 value_0x44;
    if (!fn_71010c0270(L, "ssffff|s", &file, &entity_name, &value_0x38, &value_0x3c, &value_0x40, &value_0x44,
                       &kind_name))
        return 0;
    UnkBufferString<0x80, g_unk_7101a1b750> name(entity_name);
    UnkWeakTarget* entity = FindEntity(g_unk_7101d47310, UnkTextId_l08b410(*name.Str()));
    if (entity) {
        static UnkSoundDesc s_params;
        s_params.kind.field_0x0 = 0;
        s_params.path = CFilePathStrId(file, true);
        s_params.kind.field_0x4 = fn_7100106820(
            (kind_name ? UnkTextId_l08b410(kind_name) : UnkTextId_l08b410(GameManagerIdTable().field_0xd90)).Text());
        s_params.field_0x6d = true;
        s_params.field_0x38 = value_0x38;
        s_params.field_0x3c = value_0x3c;
        s_params.field_0x40 = value_0x40;
        s_params.field_0x44 = value_0x44;
        fn_7100d7c374(reinterpret_cast<UnkEntityWithSound*>(entity), &s_params, &g_empty_str_id, false,
                      false, true);
    }
    return 0;
}
