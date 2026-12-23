// CSamusGroundMovementState::CParams' unit (tools/tu_map.py): the parkour step for a distance. The close, then
// the near (which also passes the aim component's value on), then the plain parkour tweak track fills the
// request in, the first two only within their thresholds in the player-movement tunable; the request then goes to
// the animation or to a new movement state. Names and layouts are placeholders.
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/ActionInsertRequest.h"
#include "game/AnimTime.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1455.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2689.h"
#include "types.h"

struct UnkAimHolder_l992c0c;
void fn_71003529d4(UnkAimHolder_l992c0c* self, f32 value);

// The default request: no action, the default time and start, no insert flags and the all-flags mask.
static inline ActionInsertRequest DefaultRequest_l99e714() {
    return ActionInsertRequest(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                               base::global::timeline::AllLayers().bits);
}

// A 64-bit word at a 4-byte aligned offset.
typedef u64 UnkU64Align4_l99e714 __attribute__((aligned(4)));

// An ActionInsertRequest as the words it is copied by.
struct UnkRequestWords_l99e714 {
    s64 action;
    u64 time[2];        // 0x8
    u64 start_kind;     // 0x18
    u32 start_value;    // 0x20
    u32 insert_flags;   // 0x24
    u32 mask;           // 0x28
};

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), given the vtable of the state it asks for.
struct UnkParkourParams_l99e714 {
    void* vtable;
    ActionInsertRequest request;  // 0x8
    u32 field_0x38;
    UnkU64Align4_l99e714 field_0x3c;
    u32 field_0x44;

    UnkParkourParams_l99e714(void* state_vtable, const ActionInsertRequest& other)
        : vtable(g_unk_7101a22cb8 + 2), request(DefaultRequest_l99e714()) {
        SetRequest(other);
        field_0x38 = 3;
        field_0x3c = 0;
        field_0x44 = 0;
        vtable = state_vtable;
    }

    void SetRequest(const ActionInsertRequest& other) {
        const UnkRequestWords_l99e714& from = reinterpret_cast<const UnkRequestWords_l99e714&>(other);
        UnkRequestWords_l99e714& to = reinterpret_cast<UnkRequestWords_l99e714&>(request);
        to.action = from.action;
        to.time[0] = from.time[0];
        to.time[1] = from.time[1];
        to.start_kind = from.start_kind;
        to.start_value = from.start_value;
        to.insert_flags = from.insert_flags;
        to.mask = from.mask;
    }
};
static_assert(sizeof(UnkParkourParams_l99e714) == 0x48, "layout");

// The tweak track a query finds; slot 0x18 fills a request in.
struct UnkParkourTrack_l99e714 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(ActionInsertRequest* request);
};

struct UnkParkourAimHolder_l99e714 {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* aim;  // 0x10
};

struct UnkParkourAim_l99e714 {
    u8 pad_0x0[0x94];
    f32 field_0x94;
};

struct UnkParkourOwner_l99e714 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2b0 - 0x228];
    UnkParkourAimHolder_l99e714* aim_holder;  // 0x2b0
};

struct UnkParkourMode_l99e714 {
    u8 pad_0x0[0x10];
    s32 mode;  // 0x10
};

struct UnkParkourTarget_l99e714 {
    u8 pad_0x0[0x10];
    UnkParkourMode_l99e714* mode;  // 0x10
};

struct UnkParkourState_l99e714 {
    void* vtable;
    UnkParkourTarget_l99e714* target;  // 0x8
    u8 pad_0x10[0x20];
    UnkParkourOwner_l99e714* owner;  // 0x30
};

struct UnkPlayerMovementTunable_l99e714 {
    u8 pad_0x0[0x4c];
    f32 parkour_close;  // 0x4c
    f32 parkour_near;   // 0x50
};

static inline const UnkPlayerMovementTunable_l99e714& PlayerMovementTunable() {
    return reinterpret_cast<const UnkPlayerMovementTunable_l99e714&>(g_tunable_player_movement);
}

static inline void PassAim_l99e714(UnkParkourState_l99e714* self) {
    UnkParkourAimHolder_l99e714* holder = self->owner->aim_holder;
    base::reflection::ReflectedObject* object = holder->aim;
    auto* aim = reinterpret_cast<UnkParkourAim_l99e714*>(
        fn_710009d50c(object->refl_GetDynamicClass(), fn_7100359cb0()) ? object : nullptr);
    fn_71003529d4(reinterpret_cast<UnkAimHolder_l992c0c*>(holder), aim->field_0x94);
}

void fn_710099e714(UnkParkourState_l99e714* self, f32 distance) {
    ActionInsertRequest request = DefaultRequest_l99e714();
    const UnkPlayerMovementTunable_l99e714& tunable = PlayerMovementTunable();
    if (tunable.parkour_close >= distance) {
        UnkTrackQuery query = {fn_7100c5e128(), nullptr, -1.0f};
        fn_710117b08c(self->owner->animation, &query);
        if (query.result)
            reinterpret_cast<UnkParkourTrack_l99e714*>(query.result)->vf_0x18(&request);
    }
    s64 action = request.action;
    if (action == -1 && tunable.parkour_near >= distance) {
        UnkTrackQuery query = {fn_7100c5e6c8(), nullptr, -1.0f};
        fn_710117b08c(self->owner->animation, &query);
        if (query.result) {
            reinterpret_cast<UnkParkourTrack_l99e714*>(query.result)->vf_0x18(&request);
            PassAim_l99e714(self);
        }
        action = request.action;
    }
    if (action == -1) {
        UnkTrackQuery query = {fn_7100d32498(), nullptr, -1.0f};
        fn_710117b08c(self->owner->animation, &query);
        if (query.result)
            reinterpret_cast<UnkParkourTrack_l99e714*>(query.result)->vf_0x18(&request);
        action = request.action;
    }
    if (action == -1)
        return;
    if (fn_710117ae38(self->owner->animation, request.action, false))
        request.insertFlags.bits |= 2;
    if (request.action == -1)
        return;

    UnkParkourMode_l99e714* mode = self->target->mode;
    if (mode && mode->mode == 2) {
        CAnimationComponent_SendActionRequestRecordToTrack(
            reinterpret_cast<UnkStruct_7101176ea8*>(self->owner->animation),
            reinterpret_cast<const UnkRequest_7101176ea8*>(&request), 0xf4061ff25a2163d6);
        return;
    }
    UnkParkourParams_l99e714 params(g_unk_7101a22d18 + 2, request);
    fn_710098ae04(reinterpret_cast<UnkAirTarget_B71a6*>(self->target),
                  reinterpret_cast<UnkAirRequest_B71a6*>(&params));
}
