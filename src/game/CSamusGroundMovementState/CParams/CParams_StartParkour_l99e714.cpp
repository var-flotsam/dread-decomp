// CSamusGroundMovementState::CParams' unit (tools/tu_map.py, unit 1462): the parkour step for a distance. The close, then
// the near (which also passes the aim component's value on), then the plain parkour tweak track fills the
// request in, the first two only within their distances in the player-movement tunable; the request then goes to
// the animation or to a new movement state.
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
#include "game/UnkTU2689.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkAimHolder_l992c0c;
void fn_71003529d4(UnkAimHolder_l992c0c* self, f32 value);

// TActionInsertFlagset with an assignment of its own, so that a request's assignment copies its two flag
// sets one by one after the block of plain members.
struct UnkInsertFlags_l99e714 {
    u32 bits;

    explicit UnkInsertFlags_l99e714(u32 bits_) : bits(bits_) {}
    UnkInsertFlags_l99e714(const UnkInsertFlags_l99e714& other) = default;
    UnkInsertFlags_l99e714& operator=(const UnkInsertFlags_l99e714& other) {
        bits = other.bits;
        return *this;
    }
};

// ActionInsertRequest with those flag sets.
struct UnkInsertRequest_l99e714 {
    s64 action;                          // 0x0
    ActionBlendTime time;                // 0x8
    AnimTimeRef start;                   // 0x18
    UnkInsertFlags_l99e714 insertFlags;  // 0x24
    UnkInsertFlags_l99e714 layers;       // 0x28

    UnkInsertRequest_l99e714(ActionBlendTime time_, AnimTimeRef start_, u32 layers_)
        : action(-1), time(time_), start(start_), insertFlags(0), layers(layers_) {}

    bool HasAction() const { return action != -1; }
};
static_assert(sizeof(UnkInsertRequest_l99e714) == sizeof(ActionInsertRequest), "layout");

// The default request: no action, the default time and start, no insert flags and the mask of all timeline
// layers.
static inline UnkInsertRequest_l99e714 DefaultRequest_l99e714() {
    return UnkInsertRequest_l99e714(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                    base::global::timeline::AllLayers().bits);
}

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), then the vtable of the class built on it.
struct UnkParams_l99e714 {
    void* vtable;
    UnkInsertRequest_l99e714 request;  // 0x8
    u32 field_0x38;
    Vector3 field_0x3c;

    explicit UnkParams_l99e714(void* derived_vtable)
        : vtable(&g_unk_7101a22cb8[2]),
          request(DefaultRequest_l99e714()),
          field_0x38(3),
          field_0x3c(0.0f, 0.0f, 0.0f) {
        vtable = derived_vtable;
    }
};
static_assert(sizeof(UnkParams_l99e714) == 0x48, "layout");

// The track a query finds; slot 0x18 fills in the request for its action.
struct UnkTrackResult_l99e714 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(UnkInsertRequest_l99e714* request);
};

struct UnkAimHolder_l99e714 {
    u8 pad_0x0[0x10];
    ReflectedObject* component;  // 0x10
};

struct UnkAimComponent_l99e714 {
    u8 pad_0x0[0x94];
    f32 field_0x94;
};

struct UnkGroundOwner_l99e714 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2b0 - 0x228];
    UnkAimHolder_l99e714* aim_holder;  // 0x2b0
};

struct UnkMachineState_l99e714 {
    u8 pad_0x0[0x10];
    s32 id;  // 0x10
};

struct UnkMachine_l99e714 {
    u8 pad_0x0[0x10];
    UnkMachineState_l99e714* current;  // 0x10
};

struct UnkGroundState_l99e714 {
    void* vtable;
    UnkMachine_l99e714* machine;  // 0x8
    u8 pad_0x10[0x20];
    UnkGroundOwner_l99e714* owner;  // 0x30
};

struct UnkPlayerMovementTunable_l99e714 {
    u8 pad_0x0[0x4c];
    f32 parkour_close;  // 0x4c
    f32 parkour_near;   // 0x50
};

static inline const UnkPlayerMovementTunable_l99e714& PlayerMovementTunable() {
    return reinterpret_cast<const UnkPlayerMovementTunable_l99e714&>(g_tunable_player_movement);
}

// Whether a request still without an action may take one that reaches as far as `reach`.
inline bool NeedsAction(const UnkInsertRequest_l99e714& request, const f32& reach, f32 distance) {
    return !request.HasAction() && reach >= distance;
}

static inline void MoveAim(UnkAimHolder_l99e714* holder) {
    ReflectedObject* component = holder->component;
    auto* aim = reinterpret_cast<UnkAimComponent_l99e714*>(
        fn_710009d50c(component->refl_GetDynamicClass(), fn_7100359cb0()) ? component : nullptr);
    fn_71003529d4(reinterpret_cast<UnkAimHolder_l992c0c*>(holder), aim->field_0x94);
}

void fn_710099e714(UnkGroundState_l99e714* self, f32 distance) {
    UnkInsertRequest_l99e714 request = DefaultRequest_l99e714();
    if (PlayerMovementTunable().parkour_close >= distance) {
        UnkTrackQuery query = {fn_7100c5e128(), nullptr, -1.0f};
        fn_710117b08c(self->owner->animation, &query);
        if (query.result)
            reinterpret_cast<UnkTrackResult_l99e714*>(query.result)->vf_0x18(&request);
    }
    if (NeedsAction(request, PlayerMovementTunable().parkour_near, distance)) {
        UnkTrackQuery query = {fn_7100c5e6c8(), nullptr, -1.0f};
        fn_710117b08c(self->owner->animation, &query);
        if (query.result) {
            reinterpret_cast<UnkTrackResult_l99e714*>(query.result)->vf_0x18(&request);
            MoveAim(self->owner->aim_holder);
        }
    }
    if (!request.HasAction()) {
        UnkTrackQuery query = {fn_7100d32498(), nullptr, -1.0f};
        fn_710117b08c(self->owner->animation, &query);
        if (query.result)
            reinterpret_cast<UnkTrackResult_l99e714*>(query.result)->vf_0x18(&request);
    }
    if (request.HasAction() && fn_710117ae38(self->owner->animation, request.action, false))
        request.insertFlags.bits |= 2;
    if (!request.HasAction())
        return;

    UnkMachineState_l99e714* state = self->machine->current;
    if (state && state->id == 2) {
        CAnimationComponent_SendActionRequestRecordToTrack(
            reinterpret_cast<UnkStruct_7101176ea8*>(self->owner->animation),
            reinterpret_cast<const UnkRequest_7101176ea8*>(&request), 0xf4061ff25a2163d6);
        return;
    }
    UnkParams_l99e714 params(&g_unk_7101a22d18[2]);
    params.request = request;
    fn_710098ae04(reinterpret_cast<UnkAirTarget_B71a6*>(self->machine),
                  reinterpret_cast<UnkAirRequest_B71a6*>(&params));
}
