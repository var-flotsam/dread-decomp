// Unit 1501 (tools/tu_map.py, CSamusMovement): tries to start Samus's floor slide: checks the item, the game
// state and the can't-slide track, then sends the slide's transition request to the air target.
// Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/CInventoryComponent.h"
#include "game/CMovementComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1455.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU39.h"
#include "types.h"

extern char g_unk_7101a86a98[];

struct UnkSlideMovement_b0153;
bool fn_71009ea19c(UnkSlideMovement_b0153* self);
struct UnkMove_b152;
bool IsCapsuleSweepAheadInFacingDirectionClear(UnkMove_b152* self);
struct UnkFloorSlideState_b57;
void fn_7100996c10(UnkFloorSlideState_b57* self);
struct UnkSamusMove_b50a5;
bool fn_71009ea3e4(UnkSamusMove_b50a5* self);

struct UnkAirTarget_B71a6;
struct UnkAirRequest_B71a6;

static inline const CGameBBPropID& GetQualifiedId_l9e1fd4(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

static inline ActionInsertRequest DefaultRequest_l9e1fd4() {
    return ActionInsertRequest(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                               base::global::timeline::AllLayers().bits);
}

typedef u64 UnkU64Align4_l9e1fd4 __attribute__((aligned(4)));

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8) with the floor slide request's vtable.
struct UnkSlideParams_l9e1fd4 {
    void* vtable;
    ActionInsertRequest request;  // 0x8
    u32 field_0x38;
    UnkU64Align4_l9e1fd4 field_0x3c;
    u32 field_0x44;

    UnkSlideParams_l9e1fd4()
        : vtable(reinterpret_cast<char*>(g_unk_7101a22cb8) + 0x10), request(DefaultRequest_l9e1fd4()) {
        field_0x38 = 3;
        field_0x3c = 0;
        field_0x44 = 0;
        vtable = g_unk_7101a86a98 + 0x10;
    }
};
static_assert(sizeof(UnkSlideParams_l9e1fd4) == 0x48, "layout");

// The track a query resolves, as it fills in a request.
struct UnkSlideTrack_l9e1fd4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(ActionInsertRequest* request);
    u8 pad_0x8[0x10];
    base::global::CStrId sources;  // 0x18
};

// The can't-floor-slide track: whether to block the slide.
struct UnkCantSlideTrack_l9e1fd4 {
    u8 pad_0x0[0x18];
    u8 field_0x18;
};

struct UnkSlideManager_l9e1fd4 {
    u8 pad_0x0[0xc4];
    bool field_0xc4;
    u8 pad_0xc5;
    bool field_0xc6;
    u8 pad_0xc7;
    s32 field_0xc8;
    u8 pad_0xcc[0x40];
    bool field_0x10c;
};

struct UnkSlideSettings_l9e1fd4 {
    u8 pad_0x0[0x79];
    bool field_0x79;
};

struct UnkSlideOwner_l9e1fd4 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x48];
    UnkInventory* inventory;  // 0x270
};

struct UnkSlideState_l9e1fd4 {
    u8 pad_0x0[0x10];
    s32 field_0x10;
};

struct UnkSlideMovement_l9e1fd4 {
    u8 pad_0x0[0x30];
    UnkSlideOwner_l9e1fd4* owner;  // 0x30
    u8 pad_0x38[0x1dc - 0x38];
    f32 speed;  // 0x1dc
    u8 pad_0x1e0[0x2cf8 - 0x1e0];
    u8 air_target[0x10];  // 0x2cf8
    UnkSlideState_l9e1fd4* state;  // 0x2d08
    u8 pad_0x2d10[0x51a4 - 0x2d10];
    bool field_0x51a4;
    bool field_0x51a5;
    u8 pad_0x51a6[0x51cc - 0x51a6];
    u8 field_0x51cc;
    u8 pad_0x51cd[0x53a0 - 0x51cd];
    u8 timer[8];  // 0x53a0
};
static_assert(__builtin_offsetof(UnkSlideMovement_l9e1fd4, air_target) == 0x2cf8, "layout");
static_assert(__builtin_offsetof(UnkSlideMovement_l9e1fd4, field_0x51cc) == 0x51cc, "layout");
static_assert(__builtin_offsetof(UnkSlideMovement_l9e1fd4, timer) == 0x53a0, "layout");

static inline UnkSlideManager_l9e1fd4* Manager_l9e1fd4() {
    return reinterpret_cast<UnkSlideManager_l9e1fd4*>(g_unk_7101d47310);
}

static inline bool HasSources_l9e1fd4(const UnkTrackQuery& query) {
    return query.result && static_cast<UnkTrackRecord*>(query.result)->sAction.data != &g_string_pool->empty;
}

// Looks a track up on the owner's animation; false when there is none to ask.
static inline bool FindTrack_l9e1fd4(UnkSlideOwner_l9e1fd4* owner, UnkTrackQuery* query) {
    if (!owner || !owner->animation)
        return false;
    fn_710117b08c(owner->animation, query);
    return true;
}

static inline bool IsSpinJumping_l9e1fd4(UnkAnimationComponent* animation) {
    return animation && fn_710117b348(animation, fn_7100d272e8());
}

static inline bool IsMoving_l9e1fd4(f32 speed) {
    return (speed + -0.001f > 0.0f) | (speed + 0.001f < 0.0f);
}

bool fn_71009e1fd4(UnkSlideMovement_l9e1fd4* self) {
    if (UnkInventory* inventory = self->owner->inventory) {
        if (!fn_71011428bc(inventory, GetQualifiedId_l9e1fd4(g_unk_717275aa18)))
            return false;
    }

    if (Manager_l9e1fd4()->field_0xc8 != 0 || Manager_l9e1fd4()->field_0x10c) {
        bool running = fn_710002fb70(self->timer);
        if ((running || Manager_l9e1fd4()->field_0xc4) && !Manager_l9e1fd4()->field_0xc6 &&
            reinterpret_cast<UnkPlayer*>(self->owner) == fn_7100dec788(g_unk_7101d47310))
            return false;
    }

    UnkTrackQuery cant = {fn_7100cf1628(), nullptr, -1.0f};
    FindTrack_l9e1fd4(self->owner, &cant);
    bool grounded = fn_71010d1598(reinterpret_cast<UnkGroundPlayer_b52*>(self));
    if (UnkCantSlideTrack_l9e1fd4* track = reinterpret_cast<UnkCantSlideTrack_l9e1fd4*>(cant.result)) {
        if (!grounded) {
            self->field_0x51cc = track->field_0x18;
            return true;
        }
    }

    bool can_slide = fn_71009ea19c(reinterpret_cast<UnkSlideMovement_b0153*>(self));
    self->field_0x51cc = 0;
    if (!can_slide)
        return false;

    UnkSlideState_l9e1fd4* state = self->state;
    if (state && state->field_0x10 == 3) {
        fn_7100996c10(reinterpret_cast<UnkFloorSlideState_b57*>(state));
        return true;
    }

    if (!fn_71010d1598(reinterpret_cast<UnkGroundPlayer_b52*>(self)) &&
        reinterpret_cast<const UnkSlideSettings_l9e1fd4*>(&g_unk_7172740de0)->field_0x79 &&
        fn_71009ea3e4(reinterpret_cast<UnkSamusMove_b50a5*>(self)) &&
        !IsCapsuleSweepAheadInFacingDirectionClear(reinterpret_cast<UnkMove_b152*>(self))) {
        self->field_0x51a4 = true;
        self->field_0x51a5 = true;
        return true;
    }

    UnkSlideParams_l9e1fd4 params;
    if (fn_71010d1598(reinterpret_cast<UnkGroundPlayer_b52*>(self))) {
        UnkTrackQuery tweak = {fn_7100c57edc(), nullptr, -1.0f};
        if (FindTrack_l9e1fd4(self->owner, &tweak) && HasSources_l9e1fd4(tweak)) {
            reinterpret_cast<UnkSlideTrack_l9e1fd4*>(tweak.result)->vf_0x18(&params.request);
        } else {
            f32 speed = self->speed;
            if (speed < 0.0f && IsMoving_l9e1fd4(speed) && !IsSpinJumping_l9e1fd4(self->owner->animation))
                params.request.action = 0x7b802df06f4c5ee9;
            else
                params.request.action = 0x20ee4036297fa79b;
        }
        if (IsSpinJumping_l9e1fd4(self->owner->animation)) {
            params.request.time = g_action_blend_time_zero;
            params.request.start = {kAnimTimeAbsolute, kAnimTimeFrames, 3.0f};
        }
    } else if (fn_71010d15b4(reinterpret_cast<UnkGroundPlayer_b52*>(self))) {
        params.request.action = 0x135b897efe508968;
    } else {
        params.request.action = 0xa2829c68ac092d1c;
    }
    fn_710098ae04(reinterpret_cast<UnkAirTarget_B71a6*>(self->air_target),
                  reinterpret_cast<UnkAirRequest_B71a6*>(&params));
    return true;
}
