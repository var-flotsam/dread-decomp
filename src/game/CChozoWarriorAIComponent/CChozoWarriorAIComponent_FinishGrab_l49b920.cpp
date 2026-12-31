// CChozoWarriorAIComponent unit (tools/tu_map.py unit 733): starts the event the state at +0x149cc asks for. Clears
// the grab's timer, then, with a target: in state 2 puts the owner and the target at the two ends of the path, facing
// each other, and stands the target; plays the state's action on the owner; last, resets the music.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CChozoWarriorAIComponent.h"
#include "game/CGunComponent.h"
#include "game/CInputComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkActorPosition.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkPlayer.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU54.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkVec3.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;

struct UnkWarriorLinkOwner_l49d190;

void fn_710049d190(UnkWarriorLinkOwner_l49d190* self);

extern u64 g_unk_71016499e8;  // the timeline id

// The actions of the states 1, 2 and 3, and who asks for the input's block.
extern CStrId g_unk_71726d1288 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726d1280 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726d1290 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726d1298 __attribute__((visibility("hidden")));
// The directions the left and the right actor face.
extern const UnkVec3 g_unk_7101649a20 __attribute__((visibility("hidden")));
extern const UnkVec3 g_unk_71016499f8 __attribute__((visibility("hidden")));

// A flag set with an assignment of its own, as the original copies one apart from the members before it.
struct UnkInsertFlags_l49b920 {
    u32 bits;

    UnkInsertFlags_l49b920(u32 bits_) : bits(bits_) {}
    UnkInsertFlags_l49b920(const UnkInsertFlags_l49b920& other) = default;
    UnkInsertFlags_l49b920& operator=(const UnkInsertFlags_l49b920& other) {
        bits = other.bits;
        return *this;
    }
};

// ActionInsertRequest with those flag sets.
struct UnkInsertRequest_l49b920 {
    s64 action;                          // 0x0
    ActionBlendTime time;                // 0x8
    AnimTimeRef start;                   // 0x18
    UnkInsertFlags_l49b920 insertFlags;  // 0x24
    UnkInsertFlags_l49b920 layers;       // 0x28

    UnkInsertRequest_l49b920(ActionBlendTime time_, AnimTimeRef start_, u32 layers_)
        : action(-1), time(time_), start(start_), insertFlags(0), layers(layers_) {}
    UnkInsertRequest_l49b920(s64 action_, ActionBlendTime time_, AnimTimeRef start_, u32 insertFlags_,
                             u32 layers_)
        : action(action_), time(time_), start(start_), insertFlags(insertFlags_), layers(layers_) {}
};
static_assert(sizeof(UnkInsertRequest_l49b920) == sizeof(ActionInsertRequest), "layout");

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), then the vtable of the class built on it.
struct UnkParams_l49b920 {
    void* vtable;
    UnkInsertRequest_l49b920 request;  // 0x8
    u32 field_0x38;
    Vector3 field_0x3c;

    explicit UnkParams_l49b920(void* derived_vtable)
        : vtable(&g_unk_7101a22cb8[2]),
          request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                  base::global::timeline::AllLayers().bits),
          field_0x38(3),
          field_0x3c(0.0f, 0.0f, 0.0f) {
        vtable = derived_vtable;
    }
};
static_assert(sizeof(UnkParams_l49b920) == 0x48, "layout");

// The params seen through their vtable.
struct UnkParamsBase_l49b920 {
    virtual const base::reflection::CClass* GetClass();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 GetStateId();
};

struct UnkState_l49b920 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void SetParams(UnkParamsBase_l49b920* params);

    void* machine;
    u32 id;  // 0x10
};

struct UnkMachine_l49b920 : base::UnkUpdatedStateMachine<UnkState_l49b920, 14, 15> {
    // Leaves the current state for state `id`; only state 0 may be missing, which leaves it for none.
    void ChangeState(u32 id) {
        if (current && current->id == id)
            return;
        UnkState_l49b920* found;
        bool enter;
        UnkState_l49b920* next;
        if (!Find(id, found)) {
            if (id != 0)
                return;
            next = nullptr;
            enter = false;
        } else {
            next = found;
            enter = true;
        }
        if (current) {
            current->vf_0x18(id);
            vf_0x28(current, next);
        }
        previous = current;
        current = found;
        if (enter) {
            typedef void (*EnteredFn)(UnkState_l49b920*, s32);
            s32 previous_id = previous ? previous->id : 15;
            EnteredFn entered = (*reinterpret_cast<EnteredFn**>(found))[2];
            entered(next, previous_id);
            vf_0x20(previous, next);
        }
    }
};

const u32 kStandState = 2;

// Hands the matching state the stand state's params, when they are movement params, and changes to that state
// unless busy.
struct UnkSamusMovement_l49b920 {
    u8 pad_0x0[0x2cf8];
    UnkMachine_l49b920 machine;  // 0x2cf8
};

static inline void RequestStand(UnkSamusMovement_l49b920* movement, UnkParamsBase_l49b920* params) {
    if (!fn_710009d50c(fn_71009b3854(), fn_71009b0304()))
        return;
    u32 id = params->GetStateId();
    if (id <= 14) {
        UnkState_l49b920* state;
        if (movement->machine.Find(id, state))
            state->SetParams(params);
    }
    movement->machine.pending = id;
    if (!movement->machine.busy && movement->machine.pending <= 14) {
        movement->machine.ChangeState(movement->machine.pending);
        movement->machine.pending = 15;
    }
}

// The player's gun component.
struct UnkGunOwner_l49b920 {
    u8 pad_0x0[0x2a8];
    char* gun;  // 0x2a8
};

// The id table's slot at +0x1d98.
struct UnkIdTable_l49b920 {
    u8 pad_0x0[0x1d98];
    CStrId field_0x1d98;
};

// The attack that ends in the event.
struct UnkWarriorGrab_l49b920 {
    bool field_0x0;
    u8 pad_0x1[0x1e4 - 0x1];
    u32 state;  // 0x1e4
    u8 pad_0x1e8[0x230 - 0x1e8];
    bool holding;  // 0x230
    u8 pad_0x231[0x7];
};

struct UnkWarriorEventAI_l49b920 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x147e8 - 0x38];
    UnkWarriorGrab_l49b920 grab;  // 0x147e8
    u8 pad_0x14a20[0x14b48 - 0x14a20];
    f32 timer;  // 0x14b48
};
static_assert(__builtin_offsetof(UnkWarriorEventAI_l49b920, timer) == 0x14b48, "layout");

static inline void SetAngles(UnkActor* actor, const Vector3& angles) {
    reinterpret_cast<void (*)(UnkActor*, const Vector3&, bool)>(actor->vtable[0xd8 / 8])(actor, angles, true);
}

// The angles that face `direction`: fn_710007a7f0 reads it in place (UnkTU54.h declares it by value).
static inline Vector3 AnglesOf(const UnkVec3& direction) {
    return reinterpret_cast<Vector3 (*)(const UnkVec3&)>(fn_710007a7f0)(direction);
}

// The actions of the states 1 to 3.
static const CStrId* const s_state_actions_l49b920[3] asm("g_unk_7101a3d440") = {&g_unk_71726d1288, &g_unk_71726d1280,
                                                                              &g_unk_71726d1290};

static inline const CStrId& ActionOf(u32 state) {
    return state - 1 < 3 ? *s_state_actions_l49b920[static_cast<s32>(state - 1)] : g_empty_str_id;
}

static inline UnkMgr_0xf18* MusicManager() {
    if (!g_unk_71726bc560) {
        void* manager = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(manager);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(manager);
    }
    return g_unk_71726bc560;
}

// NON_MATCHING(minor): in the inlined state change, the enter flag is cleared after next = null, the original clears it before
void fn_710049b920(UnkWarriorEventAI_l49b920* self) {
    UnkWarriorGrab_l49b920& grab = self->grab;
    self->timer = 0.0f;
    if (void* timeline = self->owner->field_0x2e8)
        fn_7100a2b7b8(static_cast<UnkTimelineComponent*>(timeline), &g_unk_71016499e8);
    if (grab.holding)
        CChozoWarriorAIComponent_ReleaseHandleAndClearTimer(reinterpret_cast<UnkChozoWarriorAI733*>(self));
    void* animation = self->owner->field_0x220;
    if (!animation)
        return;
    if (grab.state != 0) {
        if (UnkActor* target = fn_7100d7c990(self->owner)) {
            if (grab.state == 2) {
                fn_7100dfef0c(g_unk_7101d47310);
                UnkActorPosition owner_pos = fn_7100d7b7a8(self->owner);
                UnkActorPosition target_pos = fn_7100d7b7a8(target);
                f32 start = owner_pos.x;
                f32 end = owner_pos.x;
                CAIComponent_GetPathFirstLegStartX(reinterpret_cast<UnkChozoWarriorAI_b66a2*>(self), &start);
                fn_71010fc284(reinterpret_cast<UnkChozoWarriorAI_b66a2*>(self), &end);
                start += 300.0f;
                end -= 300.0f;
                bool target_ahead = target_pos.x > owner_pos.x;
                UnkActor* right = target_ahead ? target : self->owner;
                UnkActor* left = target_ahead ? self->owner : target;
                if (void* ability = target->field_0x2e0)
                    fn_71002fda50(static_cast<CAbilityComponent*>(ability), true, true);
                if (void* input = target->field_0x1d8)
                    fn_7100872460(static_cast<UnkInputComponent*>(input), true, true, &g_unk_71726d1298);
                if (fn_7100dec788(g_unk_7101d47310)) {
                    if (char* gun = reinterpret_cast<UnkGunOwner_l49b920*>(fn_7100dec788(g_unk_7101d47310))->gun)
                        fn_7100839b00(gun, false);
                }
                Vector3 left_pos(left->field_0x44, left->field_0x54, left->field_0x64);
                left_pos.x = start;
                left->vf_0xd0(&left_pos, true);
                SetAngles(left, AnglesOf(g_unk_7101649a20));
                Vector3 right_pos(right->field_0x44, right->field_0x54, right->field_0x64);
                right_pos.x = end;
                right->vf_0xd0(&right_pos, true);
                SetAngles(right, AnglesOf(g_unk_71016499f8));
                if (UnkHelper* helper = reinterpret_cast<UnkPlayer*>(target)->field_0x208) {
                    auto* movement = reinterpret_cast<UnkSamusMovement_l49b920*>(helper);
                    UnkInsertRequest_l49b920 request(
                        reinterpret_cast<const UnkIdTable_l49b920&>(GameManagerIdTable()).field_0x1d98.data->Key(),
                        ActionInsertRequest::DefaultTime(), AnimTimeRef{kAnimTimeAbsolute, kAnimTimeFrames, 16.0f}, 8,
                        base::global::timeline::AllLayers().bits);
                    if (!movement->machine.current || movement->machine.current->id != kStandState) {
                        UnkParams_l49b920 params(&g_unk_7101a22d18[2]);
                        params.request = request;
                        RequestStand(movement, reinterpret_cast<UnkParamsBase_l49b920*>(&params));
                    } else if (void* target_animation = target->field_0x220) {
                        CAnimationComponent_SendActionRequestRecordToTrack(
                            static_cast<UnkStruct_7101176ea8*>(target_animation),
                            reinterpret_cast<const UnkRequest_7101176ea8*>(&request), 0xf4061ff25a2163d6ull);
                    }
                }
            }
            fn_7100498db8(reinterpret_cast<UnkSelf*>(self));
            CStrId action = ActionOf(grab.state);
            UnkSendAction(animation, action.data->Key(), 0xf4061ff25a2163d6ull, 9,
                          base::global::timeline::AllLayers().bits);
            if (grab.state != 1)
                fn_710049d190(reinterpret_cast<UnkWarriorLinkOwner_l49d190*>(self));
        }
    }
    grab.field_0x0 = false;
    fn_7100fdcf2c(MusicManager(), 0, true, 0.2f);
    fn_7100fdcf2c(MusicManager(), 1, false, 0.2f);
    fn_7100fdbd84(MusicManager(), 0);
    fn_7100fdb9e0(MusicManager(), 7, false, -1.0f, 0.5f);
    fn_7100fdbd84(MusicManager(), 1);
}
