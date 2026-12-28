// Unit 2666 Lua binding ("ssf"): sends the named entity's animation component an action, and, for a value
// above 0, moves it to that fraction (at most 1) of the found entry's +0x28.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "game/CAnimationComponent.h"
#include "game/CCharClassEventScenarioComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2677.h"
#include "types.h"

// As src/game/CAnimationComponent/fn_7101176ea8.cpp declares it (the key is a hash).
struct UnkStruct_7101176ea8;

struct UnkReturnAreaEntry_la064c4 {
    u8 pad_0x0[0x28];
    f32 time;  // 0x28
};

// The entries fn_7101176ce8 finds: a count and, packed after it, the entries.
#pragma pack(push, 4)
struct UnkReturnAreaEntries_la064c4 {
    u32 count;
    UnkReturnAreaEntry_la064c4* items[8];
};
#pragma pack(pop)

// Declared as src/game/UnkTU1376 does; the callee also takes a time in s0, so this caller casts.
typedef void UnkSetTime_l07f0a0(UnkAnimationComponent* self, f32 time, bool flag);

// The entity registered under the hash of `name`; `flags` receives the lookup's flags.
static inline void* FindEntity_l07f0a0(UnkGameManager* manager, const char* name, u32& flags) {
    u32 main_flags = g_unk_71727bebb8;
    u64 key = StringCrc64(name, __builtin_strlen(name));
    flags = main_flags;
    return fn_7100deba8c(manager, &key, &flags);
}

static inline f32 Clamp_l07f0a0(f32 v, f32 lo, f32 hi) {
    return !(v <= lo) ? (!(v >= hi) ? v : hi) : lo;
}

s32 fn_710107f0a0(lua_State* L) {
    f32 value;
    u32 flags;
    const char* name;
    const char* action;
    if (!fn_71010c0270(L, "ssf", &name, &action, &value))
        return 0;
    void* entity = FindEntity_l07f0a0(g_unk_7101d47310, name, flags);
    if (!entity)
        return 0;
    UnkAnimationComponent* animation = reinterpret_cast<UnkAnimationComponent*>(fn_71007e4924(entity));
    if (!animation)
        return 0;
    u64 hash = StringCrc64(action, __builtin_strlen(action));
    UnkReturnAreaEntries_la064c4 entries;
    entries.count = 0;
    if (!fn_7101176ce8(reinterpret_cast<UnkStruct_7101176ea8*>(animation), &entries, reinterpret_cast<void*>(hash)))
        return 0;
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 1;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_zero,
                                          &g_anim_time_ref_start, &mask);
    if (value > 0.0f) {
        value = Clamp_l07f0a0(value, 0.0f, 1.0f);
        reinterpret_cast<UnkSetTime_l07f0a0*>(&fn_710117ab48)(animation, value * entries.items[0]->time, true);
    }
    return 0;
}
