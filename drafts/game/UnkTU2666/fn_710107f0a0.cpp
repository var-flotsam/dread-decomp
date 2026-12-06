#include "types.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CCharClassEventScenarioComponent.h"
#include "game/CSpawnerActorBlueprint.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2677.h"
#include "game/UnkAnimationComponent.h"
#include "game_s2/WeakHandle.h"

struct UnkAction_710107f0a0 {
    u8 pad_0x0[0x28];
    f32 field_0x28;  // 0x28
};

struct Unk1_710107f0a0 {
    u32 field_0x0;  // 0x0
    u32 field_0x4;  // 0x4 (low half of an unaligned pointer)
    u32 field_0x8;  // 0x8
};

bool fn_7101176ce8(UnkAnimationComponent* self, Unk1_710107f0a0* out, u64 hash);
void fn_710117ab48(UnkAnimationComponent* self, bool flag);
void fn_710117ab48(UnkAnimationComponent* self, f32 value, bool flag);

// The entity registered under the hash of `name`.
static inline void* FindEntityByName_710107f0a0(UnkGameManager* manager, const char* name) {
    u32 kind_value = g_unk_71727bebb8;
    u64 key = StringCrc64(name, __builtin_strlen(name));
    u32 kind = kind_value;
    return fn_7100deba8c(manager, &key, &kind);
}

static inline f32 Clamp_710107f0a0(f32 v, f32 lo, f32 hi) {
    return v <= lo ? lo : (v < hi ? v : hi);
}

namespace lua_bind {
s32 SetEntityAction(lua_State* L) {
    const char* name;
    const char* action;
    f32 value;
    if (!fn_71010c0270(L, "ssf", &name, &action, &value))
        return 0;
    void* entity = FindEntityByName_710107f0a0(g_unk_7101d47310, name);
    if (!entity)
        return 0;
    UnkAnimationComponent* comp = reinterpret_cast<UnkAnimationComponent*>(fn_71007e4924(entity));
    if (!comp)
        return 0;
    u64 hash = StringCrc64(action, __builtin_strlen(action));
    Unk1_710107f0a0 out;
    out.field_0x0 = 0;
    if (!fn_7101176ce8(comp, &out, hash))
        return 0;
    base::reflection::refl_EmitU32(comp, hash, 0xf4061ff25a2163d6ull, 1, &g_action_blend_time_zero, &g_anim_time_ref_start);
    if (value > 0.0f) {
        value = Clamp_710107f0a0(value, 0.0f, 1.0f);
        UnkAction_710107f0a0* act = *reinterpret_cast<UnkAction_710107f0a0**>(&out.field_0x4);
        fn_710117ab48(comp, value * act->field_0x28, true);
    }
    return 0;
}
}  // namespace lua_bind
