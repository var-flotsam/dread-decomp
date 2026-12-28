// CAbilityShinespark unit: whether a shinespark may start for the given direction and kind masks; with
// the tunable set, only while "ExecutedCoolShinesparks" has nothing recorded under the actor's name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CScenario.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkTUProperty.h"
#include "game/UnkSubId_7100fc4b34.h"
#include "types.h"

using base::global::CStrId;

extern UnkPropertyEx<0x160> g_unk_71727594f8;  // "ExecutedCoolShinesparks"

struct UnkShinespark_b56;
struct UnkShinespark_l32ec84;
struct UnkDirOut_b56;

struct UnkSparkTunable_l32edd0 {
    u8 pad_0x0[0x78];
    bool cool_sparks_once;  // 0x78
};

struct UnkSparkState_l32edd0 {
    u8 pad_0x0[0x10];
    u32 id;  // 0x10

    // Whether the state is `other`, read from the state itself.
    // CLEANUP(steering): empty barrier: keeps the second load of the state's id
    bool Is(u32 other) const {
        const UnkSparkState_l32edd0* state = this;
        // Keeps this read of the id apart from the caller's earlier ones.
        asm("" : "+r"(state));
        return state->id == other;
    }
};

struct UnkSparkVec3_l32edd0 {
    f32 x, y, z;
    UnkSparkVec3_l32edd0(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkSparkVec3_l32edd0 operator+(const UnkSparkVec3_l32edd0& o) const {
        return UnkSparkVec3_l32edd0(x + o.x, y + o.y, z + o.z);
    }
};

struct UnkShinesparkCheck_l32edd0 {
    u8 pad_0x0[0x3ac];
    UnkSparkVec3_l32edd0 dir;  // 0x3ac
    u8 pad_0x3b8[0x448 - 0x3b8];
    CStrId name;          // 0x448
    u32 allowed_dirs;     // 0x450
    u32 allowed_kinds;    // 0x454
    u8 pad_0x458[0x6b0 - 0x458];
    UnkSparkState_l32edd0* current;  // 0x6b0, of the state machine
};

static inline UnkSubId_7100fc4b34 SubId(UnkPropertyEx<0x160>& def, const CStrId& name) {
    UnkQualifiedName* qualified = reinterpret_cast<UnkQualifiedName*>(def.field_0x10);
    if (!qualified->str || !qualified->str[0])
        fn_7100ae9d7c(qualified, reinterpret_cast<GameBBPropDef*>(&def), base::global::CStrId::Empty());
    return fn_71003327a4(qualified, &name);
}

// The direction the stored aim points in, tilted up.
static inline u32 AimDir(UnkShinesparkCheck_l32edd0* self) {
    UnkSparkVec3_l32edd0 aim = self->dir + UnkSparkVec3_l32edd0(0.0f, 0.0f, 1.0f);
    return fn_710032f678(reinterpret_cast<UnkShinespark_b56*>(self), reinterpret_cast<const UnkDirOut_b56*>(&aim));
}

static inline bool HasDir(u32 mask, u32 dir) {
    return mask & (1u << dir);
}

// CLEANUP(steering): empty barrier: Is's, keeps the second load of the state's id before its test against 5
bool fn_710032edd0(UnkShinespark_l32ec84* ability, f32* dir_mask, f32* kind_mask) {
    UnkShinesparkCheck_l32edd0* self = reinterpret_cast<UnkShinesparkCheck_l32edd0*>(ability);
    const u32* dirs = reinterpret_cast<const u32*>(dir_mask);
    const u32* kinds = reinterpret_cast<const u32*>(kind_mask);
    if (!(self->allowed_kinds & *kinds))
        return false;
    const UnkSparkState_l32edd0* state = self->current;
    if (!state)
        return false;
    u32 dir;
    if (state->id == 3) {
        dir = 0;
        if (!HasDir(self->allowed_dirs, dir))
            return false;
    } else if (state->id == 4 || state->Is(5)) {
        dir = AimDir(self);
        if (!HasDir(self->allowed_dirs, dir))
            return false;
    } else {
        return false;
    }
    if (!((*dirs >> dir) & 1))
        return false;

    const UnkSparkTunable_l32edd0* tunable = reinterpret_cast<const UnkSparkTunable_l32edd0*>(&g_tunable_ability_shinespark);
    if (tunable->cool_sparks_once && self->name.data != base::global::CStrId::Empty().data) {
        UnkGameManager* manager = g_unk_7101d47310;
        CBlackboard* blackboard = &manager->field_0x968;
        auto* scenario = manager->field_0x608;
        bool executed = false;
        {
            CStrId section_id = fn_71011a2fbc(scenario);
            UnkSubId_7100fc4b34 key = SubId(g_unk_71727594f8, self->name);
            if (CBlackboard::CSection* s = fn_7101047270(blackboard, section_id))
                fn_710006d11c(s, &key.id, &executed);
        }
        if (executed)
            return false;
    }
    return true;
}
