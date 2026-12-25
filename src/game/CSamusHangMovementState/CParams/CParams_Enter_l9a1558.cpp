// CSamusHangMovementState (unit 1463): entering the hang. Puts the movement at the ledge's position, hands the
// ledge to the kind-6 state, plays the hang action for the way Samus moves, turns her to the ledge and
// registers the state's listener with it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/UnkSList.h"
#include "base/math/Vector3.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CMovementComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU437.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::Vector3;

struct CSamusMovementState2;
void fn_71009b0c74(CSamusMovementState2* self);
char* fn_7100309690(char* ability);
__attribute__((visibility("hidden"))) extern const Vector3 g_unk_710164b390;

struct UnkHangListenersTag_ovb0041;
using UnkHangListeners_l9a1558 = base::UnkSList<UnkHangListenersTag_ovb0041>;

static inline s32 IndexOf(UnkHangListeners_l9a1558* list, u64 value) {
    u32 i = 0;
    for (UnkHangListeners_l9a1558::Node* n = list->head; n; n = n->next, ++i) {
        if (n->value == value)
            return static_cast<s32>(i);
    }
    return -1;
}

// The ids of the game manager's table that the hang uses: an ability's and its two actions'.
struct UnkHangIds_l9a1558 {
    u8 pad_0x0[0x1210];
    base::global::CStrId field_0x1210;
    u8 pad_0x1218[0x1300 - 0x1218];
    base::global::CStrId field_0x1300;
    base::global::CStrId field_0x1308;
};
static_assert(__builtin_offsetof(UnkHangIds_l9a1558, field_0x1300) == 0x1300, "id table layout");

static inline const UnkHangIds_l9a1558& HangIds() {
    return reinterpret_cast<const UnkHangIds_l9a1558&>(GameManagerIdTable());
}
static inline u64 SameSideAction() {
    return HangIds().field_0x1308.data->Key();
}
static inline u64 OtherSideAction() {
    return HangIds().field_0x1300.data->Key();
}

struct UnkHangMovement_l9a1558;
struct UnkHangMovementVtable_l9a1558 {
    void* slots_0x0[0x208 / 8];
    void (*vf_0x208)(UnkHangMovement_l9a1558* self, const Vector3& direction);
    void* slots_0x210[(0x260 - 0x210) / 8];
    void (*vf_0x260)(UnkHangMovement_l9a1558* self);
    void* slots_0x268[(0x2b8 - 0x268) / 8];
    void (*vf_0x2b8)(UnkHangMovement_l9a1558* self);
};

struct UnkHangMovement_l9a1558 {
    UnkHangMovementVtable_l9a1558* vtable;
    u8 pad_0x8[0x58 - 0x8];
    f32 speed;  // 0x58
    u8 pad_0x5c[0xf9 - 0x5c];
    bool field_0xf9;
    u8 pad_0xfa[0x208 - 0xfa];
    Vector3 field_0x208;
    u8 pad_0x214[0x284 - 0x214];
    Transform aim;  // 0x284
    Vector3 field_0x2e0;
    Vector3 field_0x2ec;
    u8 pad_0x2f8[0x338 - 0x2f8];
    Transform body;  // 0x338
    u8 pad_0x394[2];
    bool enabled;  // 0x396
    u8 pad_0x397[0x3a8 - 0x397];
    u8 field_0x3a8;

    void ClearField0xf9() {
        if (field_0xf9) {
            field_0xf9 = false;
            vtable->vf_0x260(this);
        }
    }
    void SetField0x3a8() {
        if (field_0x3a8 != 1) {
            field_0x3a8 = 1;
            vtable->vf_0x2b8(this);
        }
    }
};
static_assert(__builtin_offsetof(UnkHangMovement_l9a1558, field_0x2e0) == 0x2e0, "movement layout");
static_assert(__builtin_offsetof(UnkHangMovement_l9a1558, field_0x3a8) == 0x3a8, "movement layout");

// The state of kind 6, which holds on to the ledge.
struct UnkHangEntry_l9a1558 {
    u8 pad_0x0[0x10];
    s32 id;  // 0x10
    u8 pad_0x14[0x19c - 0x14];
    Vector3 position;   // 0x19c
    Vector3 direction;  // 0x1a8
    u8 pad_0x1b4[4];
    WeakHandle* target;  // 0x1b8
    bool field_0x1c0;
};
static_assert(__builtin_offsetof(UnkHangEntry_l9a1558, field_0x1c0) == 0x1c0, "entry layout");

struct UnkHangMachine_l9a1558 {
    u8 pad_0x0[0x20];
    base::UnkCountedArray<UnkHangEntry_l9a1558*, 8> states;  // 0x20
};

struct UnkHangGrabState_l9a1558 {
    u8 pad_0x0[0x10];
    s32 id;
};

struct UnkHangGrab_l9a1558 {
    u8 pad_0x0[0x50];
    UnkHangGrabState_l9a1558* state;  // 0x50
    u8 pad_0x58[0x360 - 0x58];
    u8 grabbing;  // 0x360
};

struct UnkHangInput_l9a1558 {
    u8 pad_0x0[0x9ec];
    f32 x;  // 0x9ec
    f32 y;  // 0x9f0
};

struct UnkHangOwner_l9a1558 {
    u8 pad_0x0[0x1d8];
    UnkHangInput_l9a1558* input;  // 0x1d8
    u8 pad_0x1e0[0x220 - 0x1e0];
    void* animation;  // 0x220
    u8 pad_0x228[0x2b0 - 0x228];
    UnkHangGrab_l9a1558* grab;  // 0x2b0
    u8 pad_0x2b8[0x2e0 - 0x2b8];
    UnkAbilitySet* abilities;  // 0x2e0
};

// What the state was entered with.
struct UnkHangRequest_l9a1558 {
    u8 pad_0x0[0x48];
    Vector3 position;         // 0x48
    Vector3 ledge_position;   // 0x54
    Vector3 ledge_direction;  // 0x60
    UnkWeakTarget* target;    // 0x70
    f32 side;                 // 0x78
    u8 pad_0x7c[0x98 - 0x7c];
    u64 action;  // 0x98: -1 for none
};
static_assert(__builtin_offsetof(UnkHangRequest_l9a1558, action) == 0x98, "request layout");

struct UnkHangLedge_l9a1558 {
    u8 pad_0x0[0x128];
    UnkHangListeners_l9a1558 listeners;  // 0x128
};

struct UnkHangLedgeRef_l9a1558 {
    u8 pad_0x0[0x10];
    UnkHangLedge_l9a1558* ledge;  // 0x10
};

struct UnkHangState_l9a1558 {
    u8 pad_0x0[8];
    UnkHangMachine_l9a1558* machine;  // 0x8
    u8 pad_0x10[0x30 - 0x10];
    UnkHangOwner_l9a1558* owner;        // 0x30
    UnkHangMovement_l9a1558* movement;  // 0x38
    u8 pad_0x40[0x188 - 0x40];
    u8 listener[8];  // 0x188, the part registered with the ledge
    Vector3 field_0x190;
    u8 pad_0x19c[0x1b8 - 0x19c];
    UnkHangLedgeRef_l9a1558* ledge;  // 0x1b8
    u8 pad_0x1c0[4];
    f32 field_0x1c4;
    f32 start_x;        // 0x1c8
    f32 start_y;        // 0x1cc
    bool moved_x;       // 0x1d0
    bool moved_y;       // 0x1d1
    f32 grab_x;         // 0x1d4
    f32 grab_y;         // 0x1d8
    bool grab_moved_x;  // 0x1dc
    bool grab_moved_y;  // 0x1dd
    u8 was_grabbing;    // 0x1de
    UnkHangRequest_l9a1558* request;  // 0x1e0
};
static_assert(__builtin_offsetof(UnkHangState_l9a1558, request) == 0x1e0, "state layout");

static constexpr u64 kMainTrack = 0xf4061ff25a2163d6;
static constexpr f32 kQuarterTurn = 1.5707964f;

// Sends the action to the main track from its start, blended in over `blend` (an ActionBlendTime, untyped as
// CAnimationComponent_SendActionToTrack takes it).
static inline bool SendWithBlend(void* target, u64 id, UnkFlags_7101176ea8 flags, const void* blend,
                                 UnkFlags_7101176ea8 layers) {
    return CAnimationComponent_SendActionToTrack(
        target, id, kMainTrack, reinterpret_cast<base::reflection::UnkReflTypeIdArg*>(&flags), blend,
        &g_anim_time_ref_start, reinterpret_cast<base::reflection::UnkReflTypeIdArg*>(&layers));
}

void fn_71009a1558(UnkHangState_l9a1558* self) {
    fn_71009b0c74(reinterpret_cast<CSamusMovementState2*>(self));
    UnkHangMovement_l9a1558* movement = self->movement;
    if (movement->enabled) {
        movement->body.SetTranslation(self->request->position);
        movement->field_0x2e0 = Vector3(0.0f, 0.0f, 0.0f);
        movement->field_0x2ec = Vector3(0.0f, 0.0f, 0.0f);
        fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(self->movement),
                      reinterpret_cast<const UnkMovementVec_71010d08d4*>(&g_unk_710164b390), true);
        self->movement->field_0x208 = Vector3(0.0f, 0.0f, 0.0f);

        if (UnkHangMachine_l9a1558* machine = self->machine) {
            if (UnkHangEntry_l9a1558* entry = base::FindState(machine->states, 6)) {
                entry->position = self->request->ledge_position;
                entry->direction = self->request->ledge_direction;
                AssignRef(&entry->target, GetWeakHandle(self->request->target));
                entry->field_0x1c0 = false;
            }
        }

        UnkHangGrab_l9a1558* grab = self->owner->grab;
        bool grabbing = grab && grab->state && grab->state->id == 2;
        if (UnkAbilitySet* abilities = self->owner->abilities) {
            if (UnkAbility* ability = fn_71003012f8(abilities, HangIds().field_0x1210))
                fn_7100309690(reinterpret_cast<char*>(ability));
        }

        // Whether she already moves or aims to the ledge's side.
        bool same_side = false;
        if (void* animation = self->owner->animation) {
            if (grabbing) {
                same_side = (self->request->side > 0.0f && self->movement->speed > 0.0f) ||
                            (self->request->side <= 0.0f && self->movement->speed <= 0.0f);
            } else {
                same_side = (self->request->side > 0.0f && movement->aim.GetAngle().y > 1.5f) ||
                            (self->request->side <= 0.0f && movement->aim.GetAngle().y < -1.5f);
            }
            if (self->request->action != static_cast<u64>(-1)) {
                UnkSendAction(animation, self->request->action, kMainTrack, 9,
                              base::global::timeline::AllLayers().bits);
            } else if (same_side) {
                UnkSendAction(animation, SameSideAction(), kMainTrack, 9,
                              base::global::timeline::AllLayers().bits);
            } else {
                SendWithBlend(animation, OtherSideAction(), 9,
                              grabbing ? &g_action_blend_time_zero : &g_action_blend_time_default,
                              base::global::timeline::AllLayers().bits);
            }
        }
        if (grabbing)
            fn_710034ff84(reinterpret_cast<UnkDrainNotify_l7738c8*>(grab), 1);

        f32 side = self->request->side;
        bool turn_back = (side > 0.0f && !same_side) || (side <= 0.0f && same_side);
        movement->body.SetAngle(Vector3(0.0f, turn_back ? -kQuarterTurn : kQuarterTurn, 0.0f));

        Vector3 facing(self->request->side > 0.0f ? 1.0f : -1.0f, 0.0f, 0.0f);
        self->movement->vtable->vf_0x208(self->movement, facing);
        self->movement->ClearField0xf9();
        self->movement->SetField0x3a8();

        if (self->ledge && self->ledge->ledge) {
            UnkHangListeners_l9a1558* listeners = &self->ledge->ledge->listeners;
            u64 listener = reinterpret_cast<u64>(self->listener);
            if (IndexOf(listeners, listener) < 0)
                listeners->PushBack(listener);
        }
        self->field_0x190 = Vector3(0.0f, 0.0f, 0.0f);
        self->field_0x1c4 = 0.0f;
    }

    if (UnkHangInput_l9a1558* input = self->owner->input) {
        self->start_x = input->x;
        self->start_y = input->y;
    }
    self->moved_x = false;
    self->moved_y = false;
    self->grab_x = 0.0f;
    self->grab_y = 0.0f;
    self->grab_moved_x = false;
    self->grab_moved_y = false;
    self->was_grabbing = self->owner->grab ? self->owner->grab->grabbing : 0;
}
