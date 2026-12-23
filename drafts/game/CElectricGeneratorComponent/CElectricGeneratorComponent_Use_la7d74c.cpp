// CElectricGeneratorComponent's unit: the level-change use. It tells the script, puts the user's movement in
// the interact state (12) with its parameters, fades the screen and starts the use. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CSamusInteractMovementState/CParams.h"
#include "game/CUsableComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkStateMachineFind.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2656.h"
#include "reflected/CSamusInteractMovementState/CParams.h"
#include "types.h"

__attribute__((visibility("hidden"))) extern const u8 g_unk_710164b570[];

// An animation request without its action: an id (-1 for none), the blend time, the start and the layers.
struct UnkMoveTransition_la7d74c {
    s64 id;
    ActionBlendTime blend;
    AnimTimeRef start;
    u32 field_0x24;
    u32 mask;

    UnkMoveTransition_la7d74c(ActionBlendTime b, AnimTimeRef s, u32 m)
        : id(-1), blend(b), start(s), field_0x24(0), mask(m) {}
    UnkMoveTransition_la7d74c()
        : UnkMoveTransition_la7d74c(g_action_blend_time_default, g_anim_time_ref_start,
                                    base::global::timeline::AllLayers().bits) {}
};
static_assert(sizeof(UnkMoveTransition_la7d74c) == 0x30, "layout");

typedef u64 UnkU64Align4_la7d74c __attribute__((aligned(4)));

// CSamusInteractMovementState::CParams (vtable g_unk_7101a874c0) over CSamusMovementState::CParams.
struct UnkInteractParams_la7d74c {
    void* vtable;
    UnkMoveTransition_la7d74c transition;  // 0x8
    u32 field_0x38;
    UnkU64Align4_la7d74c field_0x3c;
    u32 field_0x44;

    UnkInteractParams_la7d74c() : vtable(reinterpret_cast<char*>(g_unk_7101a22cb8) + 0x10), transition() {
        field_0x38 = 3;
        field_0x3c = 0;
        field_0x44 = 0;
        vtable = reinterpret_cast<char*>(g_unk_7101a874c0) + 0x10;
    }
};
static_assert(sizeof(UnkInteractParams_la7d74c) == 0x48, "layout");

struct UnkSmState_la7d74c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Enter(s32 previous);  // 0x10
    virtual void Leave(s32 next);      // 0x18
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void SetParams(void* params);  // 0x30
    u64 field_0x8;
    s32 id;
};

// The states are only 4-aligned after the count.
typedef UnkSmState_la7d74c* __attribute__((aligned(4))) UnkSmStatePtr_la7d74c;

struct UnkSmMachine_la7d74c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void Entered(UnkSmState_la7d74c* previous, UnkSmState_la7d74c* next);  // 0x20
    virtual void Left(UnkSmState_la7d74c* current, UnkSmState_la7d74c* next);      // 0x28

    u64 field_0x8;
    UnkSmState_la7d74c* current;
    UnkSmState_la7d74c* previous;
    u32 count;
    UnkSmStatePtr_la7d74c states[16];
    s32 pending;
    bool busy;

    UnkSmState_la7d74c* Find(s32 state) { return FindStateById(states, count, state); }

    // Asks for state `state` and switches to it unless busy; `none` marks no request.
    bool Request(s32 state, s32 none) {
        pending = state;
        if (busy)
            return true;
        UnkSmState_la7d74c* cur = current;
        if (!cur || cur->id != state) {
            if (UnkSmState_la7d74c* next = Find(state)) {
                if (cur) {
                    cur->Leave(state);
                    Left(current, next);
                }
                previous = current;
                current = next;
                next->Enter(previous ? previous->id : none);
                Entered(previous, next);
            }
        }
        pending = none;
        return true;
    }
};
static_assert(__builtin_offsetof(UnkSmMachine_la7d74c, pending) == 0xa4, "layout");

struct UnkUserMovement_la7d74c {
    u8 pad_0x0[0x2cf8];
    UnkSmMachine_la7d74c machine;  // 0x2cf8
};

struct UnkUser_la7d74c {
    u8 pad_0x0[0x208];
    UnkUserMovement_la7d74c* movement;  // 0x208
};

struct UnkElectricGenerator_la7d74c {
    u8 pad_0x0[0x100];
    UnkSmMachine_la7d74c machine;  // 0x100
};

static inline const char* OrEmpty_la7d74c(const char* s) { return s ? s : g_empty_text; }

// CLEANUP(steering): barrier: FindStateById's, keeps the byte-count test of the state search
bool fn_7100a7d74c(UnkElectricGenerator_la7d74c* self, UnkUser_la7d74c* user, const char* const* level) {
    if (!user)
        return false;
    fn_7100000790("Scenario.OnLevelChangeUse", "s", OrEmpty_la7d74c(*level));
    if (UnkUserMovement_la7d74c* movement = user->movement) {
        UnkInteractParams_la7d74c params;
        if (fn_710009d50c(CSamusInteractMovementState::CParams::refl_GetClass(), fn_71009b0304())) {
            if (UnkSmState_la7d74c* state = movement->machine.Find(12))
                state->SetParams(&params);
            movement->machine.Request(12, 15);
        }
    }
    base::math::CVector3D color = {0.0f, 0.0f, 0.0f};
    fn_7101053c14(g_unk_7101d47310->field_0x1040, 0.033f, 1.0f, &color, 1.0f);
    UnkShipRecharge_A5_b73* usable = reinterpret_cast<UnkShipRecharge_A5_b73*>(self);
    u64 a = fn_7100aa1f50(usable, 1);
    u64 b = fn_7100aa1888(usable, 1);
    fn_7100aa0b04(reinterpret_cast<UnkUsableVirt_A6_b62*>(self), a, b, g_unk_710164b570);
    return self->machine.Request(1, 8);
}
