// UnkTU812 (next to CEmmyAttackComponent): whether an Emmy's attack hits `other`, refusing while the
// Emmy is stunned or busy and in some states of the player before the base decides.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityOpticCamouflage.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU39.h"
#include "game/UnkTU811.h"
#include "types.h"

using base::reflection::ReflectedObject;

// An UnkHangMoveState_A6_b70, with the id base::FindState looks for.
struct UnkHangState_l56a6a8 {
    void* vtable;
    u8 pad_0x8[0x8];
    s32 id;  // 0x10
};

struct UnkHangMove_l56a6a8 {
    u8 pad_0x0[0x2d08];
    UnkHangState_l56a6a8* current;  // 0x2d08
    u8 pad_0x2d10[0x2d18 - 0x2d10];
    base::UnkCountedArray<UnkHangState_l56a6a8*, 15> states;  // 0x2d18
};

// The tunable's mode (+0x38).
struct UnkEmmyTunable_l56a6a8 {
    u8 pad_0x0[0x38];
    u32 mode;  // 0x38
};

struct UnkEmmyAI_l56a6a8 {
    u8 pad_0x0[0x29350];
    u8 stun_timer[0xc8];  // 0x29350
    u8 busy_timer[0xb0e];  // 0x29418
    bool busy;  // 0x29f26
};
static_assert(__builtin_offsetof(UnkEmmyAI_l56a6a8, busy) == 0x29f26, "layout");

struct UnkEmmyAI_551470;
bool fn_7100551470(UnkEmmyAI_551470* self);

struct UnkHitKind_l56a6a8 {
    u8 pad_0x0[0x18];
    u64 hash;  // 0x18
};

struct UnkHitSource_l56a6a8 {
    u8 pad_0x0[0x10];
    UnkHitKind_l56a6a8* kind;  // 0x10
};

struct UnkEmmyAttack_l56a6a8 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

s32 fn_7101135434(UnkEmmyAttack_l56a6a8* self, UnkActor* other, UnkHitSource_l56a6a8** source,
                   UnkHitKind_l56a6a8* attack, u32 flag);

s32 fn_710056a6a8(UnkEmmyAttack_l56a6a8* self, UnkActor* other, UnkHitSource_l56a6a8** source,
                   UnkHitKind_l56a6a8* attack, u32 flag) {
    // The owner's AI component, kept only when it is a CEmmyAIComponent.
    auto* ai = static_cast<ReflectedObject*>(self->owner->field_0x240);
    bool is_emmy = false;
    if (ai) {
        if (fn_710009d50c(ai->refl_GetDynamicClass(), fn_710053b934())) {
            auto* emmy = reinterpret_cast<UnkEmmyAI_l56a6a8*>(ai);
            if (fn_710002fb70(emmy->stun_timer))
                return 0;
            if ((fn_710002fb70(emmy->busy_timer) || emmy->busy) &&
                fn_7100551470(reinterpret_cast<UnkEmmyAI_551470*>(emmy)))
                return 0;
            is_emmy = true;
        } else {
            ai = nullptr;
        }
    }
    if (reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310)) == other) {
        const bool paused = fn_7100df5740(g_unk_7101d47310);
        const u32 mode = reinterpret_cast<UnkEmmyTunable_l56a6a8*>(&g_tunable_ability_optic_camouflage)->mode;
        if ((mode == 1 || mode == 2) && paused)
            return 0;
        const bool emmy_paused = is_emmy && paused;
        if (emmy_paused) {
            const bool grabbing = fn_71005436e8(reinterpret_cast<UnkEmmyAIComponent_b46a1*>(ai));
            if (attack && !grabbing && attack->hash == 0x3ef2e860f334c5d1)
                return 0;
        }
        auto* move = static_cast<UnkHangMove_l56a6a8*>(other->field_0x208);
        if (move && *source && (*source)->kind) {
            const u32 kind = fn_71009a60fc();
            if (kind <= 14) {
                UnkHangState_l56a6a8* state = base::FindState(move->states, kind);
                if (state && move->current == state &&
                    fn_71009ad440(reinterpret_cast<UnkHangMoveState_A6_b70*>(state))) {
                    const u64 hash = (*source)->kind->hash;
                    if (hash == 0x88ab87ce686750f7 || hash == 0x3b85cb706bc00f98)
                        return 0;
                }
            }
        }
    }
    return fn_7101135434(self, other, source, attack, flag);
}
