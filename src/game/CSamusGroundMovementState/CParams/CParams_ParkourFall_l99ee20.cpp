// CSamusGroundMovementState::CParams unit (tools/tu_map.py, unit 1462): the parkour fall. Lets the current
// CCharClassTweakParkourFallActionTrack fill in an action request, moves the aim by the aim component's value and plays
// the action, at once in state 2 and else through the state machine.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "base/math/Vector3.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1455.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkAimHolder_l992c0c;
void fn_71003529d4(UnkAimHolder_l992c0c* self, f32 value);

// TActionInsertFlagset with an assignment of its own, so that a request's assignment copies its two flag
// sets one by one after the block of plain members.
struct UnkInsertFlags_l99ee20 {
    u32 bits;

    explicit UnkInsertFlags_l99ee20(u32 bits_) : bits(bits_) {}
    UnkInsertFlags_l99ee20(const UnkInsertFlags_l99ee20& other) = default;
    UnkInsertFlags_l99ee20& operator=(const UnkInsertFlags_l99ee20& other) {
        bits = other.bits;
        return *this;
    }
};

// ActionInsertRequest with those flag sets.
struct UnkInsertRequest_l99ee20 {
    s64 action;                          // 0x0
    ActionBlendTime time;                // 0x8
    AnimTimeRef start;                   // 0x18
    UnkInsertFlags_l99ee20 insertFlags;  // 0x24
    UnkInsertFlags_l99ee20 layers;       // 0x28

    UnkInsertRequest_l99ee20(ActionBlendTime time_, AnimTimeRef start_, u32 layers_)
        : action(-1), time(time_), start(start_), insertFlags(0), layers(layers_) {}
};
static_assert(sizeof(UnkInsertRequest_l99ee20) == sizeof(ActionInsertRequest), "layout");

// The default request: no action, the default time and start, no insert flags and the mask of all timeline
// layers.
static inline UnkInsertRequest_l99ee20 DefaultRequest_l99ee20() {
    return UnkInsertRequest_l99ee20(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                    base::global::timeline::AllLayers().bits);
}

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), then the vtable of the class built on it.
struct UnkParams_l99ee20 {
    void* vtable;
    UnkInsertRequest_l99ee20 request;  // 0x8
    u32 field_0x38;
    Vector3 field_0x3c;

    explicit UnkParams_l99ee20(void* derived_vtable)
        : vtable(&g_unk_7101a22cb8[2]),
          request(DefaultRequest_l99ee20()),
          field_0x38(3),
          field_0x3c(0.0f, 0.0f, 0.0f) {
        vtable = derived_vtable;
    }
};
static_assert(sizeof(UnkParams_l99ee20) == 0x48, "layout");

// The track a query finds; slot 0x18 fills in the request for its action.
struct UnkTrackResult_l99ee20 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(UnkInsertRequest_l99ee20* request);
};

struct UnkAimHolder_l99ee20 {
    u8 pad_0x0[0x10];
    ReflectedObject* component;  // 0x10
};

struct UnkAimComponent_l99ee20 {
    u8 pad_0x0[0x94];
    f32 field_0x94;
};

struct UnkGroundOwner_l99ee20 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2b0 - 0x228];
    UnkAimHolder_l99ee20* aim_holder;  // 0x2b0
};

struct UnkMachineState_l99ee20 {
    u8 pad_0x0[0x10];
    s32 id;  // 0x10
};

struct UnkMachine_l99ee20 {
    u8 pad_0x0[0x10];
    UnkMachineState_l99ee20* current;  // 0x10
};

struct UnkGroundState_l99ee20 {
    void* vtable;
    UnkMachine_l99ee20* machine;  // 0x8
    u8 pad_0x10[0x20];
    UnkGroundOwner_l99ee20* owner;  // 0x30
};

static inline void MoveAim(UnkAimHolder_l99ee20* holder) {
    ReflectedObject* component = holder->component;
    auto* aim = reinterpret_cast<UnkAimComponent_l99ee20*>(
        fn_710009d50c(component->refl_GetDynamicClass(), fn_7100359cb0()) ? component : nullptr);
    fn_71003529d4(reinterpret_cast<UnkAimHolder_l992c0c*>(holder), aim->field_0x94);
}

void fn_710099ee20(UnkGroundState_l99ee20* self) {
    UnkInsertRequest_l99ee20 request = DefaultRequest_l99ee20();
    UnkTrackQuery query = {fn_7100d32a38(), nullptr, -1.0f};
    fn_710117b08c(self->owner->animation, &query);
    if (!query.result)
        return;
    reinterpret_cast<UnkTrackResult_l99ee20*>(query.result)->vf_0x18(&request);
    if (request.action != -1 && fn_710117ae38(self->owner->animation, request.action, false))
        request.insertFlags.bits |= 2;
    if (request.action == -1)
        return;

    MoveAim(self->owner->aim_holder);

    UnkMachineState_l99ee20* state = self->machine->current;
    if (state && state->id == 2) {
        CAnimationComponent_SendActionRequestRecordToTrack(
            reinterpret_cast<UnkStruct_7101176ea8*>(self->owner->animation),
            reinterpret_cast<const UnkRequest_7101176ea8*>(&request), 0xf4061ff25a2163d6);
        return;
    }
    UnkParams_l99ee20 params(&g_unk_7101a22d18[2]);
    params.request = request;
    fn_710098ae04(reinterpret_cast<UnkAirTarget_B71a6*>(self->machine),
                  reinterpret_cast<UnkAirRequest_B71a6*>(&params));
}
