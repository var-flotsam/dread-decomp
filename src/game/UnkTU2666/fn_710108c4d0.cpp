// Unit 2666 Lua binding: plays a sound (a file path) on the entity named by the second argument, with
// four float parameters, through one function-local set of sound parameters.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/snd/SoundHandle.h"
#include "game/UnkGameManager.h"
#include "game/UnkLuaStrData.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2677.h"
#include "game/sound/UnkSoundDesc.h"
#include "base/UnkAtExit.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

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

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

void fn_710034e0b8(void* desc);  // UnkSoundDesc's destructor

// The sound parameters in the unit's block, and their guard.
struct UnkSoundStatics_l08c4d0 {
    u64 guard;
    u8 pad_0x8[0x228 - 0x8];
    UnkSoundDesc params;  // 0x228
};
static_assert(__builtin_offsetof(UnkSoundStatics_l08c4d0, params) == 0x228, "layout");
extern UnkSoundStatics_l08c4d0 g_unk_7172a019b0 __attribute__((visibility("hidden")));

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
            UnkSoundStatics_l08c4d0& statics = g_unk_7172a019b0;
            if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&statics.guard), __ATOMIC_ACQUIRE) & 1), 0)) {
                if (__cxa_guard_acquire(&statics.guard)) {
                    new (&statics.params) UnkSoundDesc;
                    __cxa_atexit(fn_710034e0b8, &statics.params, g_unk_7101a19000);
                    __cxa_guard_release(&statics.guard);
                }
            }
            UnkSoundDesc& params = statics.params;
            params.kind.field_0x0 = 0;
            params.path = CFilePathStrId(path_name, true);
            params.field_0x6d = true;
            params.field_0x38 = a;
            params.field_0x3c = b;
            params.field_0x40 = c;
            params.field_0x44 = d;
            fn_7100d7c374(reinterpret_cast<UnkEntityWithSound*>(entity), &params, &g_empty_str_id, false, false,
                          true);
        }
    }
    return 0;
}
