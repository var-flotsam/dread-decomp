// Unit 1501 (CSamusMovement): tries to start Samus's floor slide: checks the item, the game state and the
// can't-slide track, then sends the slide's request to the air target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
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
#include "game/UnkTU39.h"
#include "types.h"

extern char g_unk_7101a86a98[];

struct UnkSlideMovement_b0153;
bool fn_71009ea19c(UnkSlideMovement_b0153* self);
struct UnkSamusMove_b50a5;
bool IsCapsuleSweepAheadInFacingDirectionClear(UnkSamusMove_b50a5* self);
struct UnkFloorSlideState_b57;
void fn_7100996c10(UnkFloorSlideState_b57* self);

struct UnkAirTarget_B71a6;
struct UnkAirRequest_B71a6;

typedef u64 UnkU64Align4_l9e1fd4 __attribute__((aligned(4)));

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8) with the floor slide request's vtable.
struct UnkSlideParams_l9e1fd4 {
    void* vtable;
    ActionInsertRequest request;  // 0x8
    u32 field_0x38;
    UnkU64Align4_l9e1fd4 field_0x3c;
    u32 field_0x44;

    UnkSlideParams_l9e1fd4()
        : vtable(reinterpret_cast<char*>(g_unk_7101a22cb8) + 0x10),
          request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                  base::global::timeline::AllLayers().bits) {
        request.insertFlags.bits |= 1;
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

struct UnkSlideFlags_l9e1fd4 {
    bool field_0x0;
    bool field_0x1;
    u8 pad_0x2[0x26];
    u8 field_0x28;

    void Enable() {
        field_0x0 = true;
        field_0x1 = true;
    }
};

// The movement as the ground state's callers see it.
struct UnkGroundPlayerSlot_b52;
struct UnkGroundPlayerState_b52;
struct UnkGroundPlayer_b52 {
    u8 unk_0x0[0x128];
    UnkGroundPlayerSlot_b52* field_0x128;
    u8 unk_0x130[0x24];
    f32 dir_x;  // 0x154
    f32 dir_y;
    f32 dir_z;
    u8 unk_0x160[0x2d08 - 0x160];
    UnkGroundPlayerState_b52* state;  // 0x2d08
};

// The same movement, with the fields the floor slide reads.
struct UnkSlideMovement_l9e1fd4 {
    u8 pad_0x0[0x30];
    UnkSlideOwner_l9e1fd4* owner;  // 0x30
    u8 pad_0x38[0x1dc - 0x38];
    f32 speed;  // 0x1dc
    u8 pad_0x1e0[0x2cf8 - 0x1e0];
    u8 air_target[0x10];           // 0x2cf8
    UnkSlideState_l9e1fd4* state;  // 0x2d08
    u8 pad_0x2d10[0x51a4 - 0x2d10];
    UnkSlideFlags_l9e1fd4 flags;  // 0x51a4
    u8 pad_0x51cd[0x53a0 - 0x51cd];
    u8 timer[8];  // 0x53a0
};
static_assert(__builtin_offsetof(UnkSlideMovement_l9e1fd4, air_target) == 0x2cf8, "layout");
static_assert(__builtin_offsetof(UnkSlideMovement_l9e1fd4, flags) == 0x51a4, "layout");
static_assert(__builtin_offsetof(UnkSlideMovement_l9e1fd4, timer) == 0x53a0, "layout");

static inline UnkSlideManager_l9e1fd4* Manager_l9e1fd4() {
    return reinterpret_cast<UnkSlideManager_l9e1fd4*>(g_unk_7101d47310);
}

static inline const CGameBBPropID& GetQualifiedId_l9e1fd4(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

static inline UnkGroundPlayer_b52* Ground_l9e1fd4(UnkSlideMovement_l9e1fd4* self) {
    return reinterpret_cast<UnkGroundPlayer_b52*>(self);
}

// Asks the owner's animation for a track, when there is one to ask.
static inline void FindTrack_l9e1fd4(UnkSlideOwner_l9e1fd4* owner, UnkTrackQuery* query) {
    if (owner && owner->animation)
        fn_710117b08c(owner->animation, query);
}

static inline bool HasSources_l9e1fd4(const UnkTrackQuery& query) {
    return query.result &&
           reinterpret_cast<UnkSlideTrack_l9e1fd4*>(query.result)->sources.data != &g_string_pool->empty;
}

static inline bool IsSpinJumping_l9e1fd4(UnkAnimationComponent* animation) {
    return animation && fn_710117b348(animation, fn_7100d272e8());
}

static inline bool IsNearZero_l9e1fd4(f32 value) {
    return value - 0.001f <= 0.0f && value + 0.001f >= 0.0f;
}

bool fn_71009e1fd4(UnkGroundPlayer_b52* player) {
    UnkSlideMovement_l9e1fd4* self = reinterpret_cast<UnkSlideMovement_l9e1fd4*>(player);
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

    UnkSlideFlags_l9e1fd4& flags = self->flags;
    UnkTrackQuery cant = {fn_7100cf1628(), nullptr, -1.0f};
    FindTrack_l9e1fd4(self->owner, &cant);
    const bool grounded = fn_71010d1598(Ground_l9e1fd4(self));
    const UnkCantSlideTrack_l9e1fd4* track = reinterpret_cast<const UnkCantSlideTrack_l9e1fd4*>(cant.result);
    if (!grounded && track) {
        flags.field_0x28 = track->field_0x18;
        return true;
    }

    const bool can_slide = fn_71009ea19c(reinterpret_cast<UnkSlideMovement_b0153*>(self));
    flags.field_0x28 = 0;
    if (!can_slide)
        return false;

    UnkSlideState_l9e1fd4* state = self->state;
    if (state && state->field_0x10 == 3) {
        fn_7100996c10(reinterpret_cast<UnkFloorSlideState_b57*>(state));
        return true;
    }

    if (!fn_71010d1598(Ground_l9e1fd4(self)) &&
        reinterpret_cast<const UnkSlideSettings_l9e1fd4*>(&g_tunable_samus_movement)->field_0x79 &&
        fn_71009ea3e4(reinterpret_cast<UnkSamusMovement*>(self)) &&
        !IsCapsuleSweepAheadInFacingDirectionClear(reinterpret_cast<UnkSamusMove_b50a5*>(self))) {
        flags.Enable();
        return true;
    }

    UnkAirTarget_B71a6* target = reinterpret_cast<UnkAirTarget_B71a6*>(self->air_target);
    UnkSlideParams_l9e1fd4 params;
    if (fn_71010d1598(Ground_l9e1fd4(self))) {
        UnkTrackQuery tweak = {fn_7100c57edc(), nullptr, -1.0f};
        FindTrack_l9e1fd4(self->owner, &tweak);
        if (HasSources_l9e1fd4(tweak)) {
            reinterpret_cast<UnkSlideTrack_l9e1fd4*>(tweak.result)->vf_0x18(&params.request);
        } else {
            f32 speed = self->speed;
            if (!IsNearZero_l9e1fd4(speed) && speed < 0.0f &&!IsSpinJumping_l9e1fd4(self->owner->animation))
                params.request.action = 0x7b802df06f4c5ee9;
            else
                params.request.action = 0x20ee4036297fa79b;
        }
        if (IsSpinJumping_l9e1fd4(self->owner->animation)) {
            params.request.start = {kAnimTimeAbsolute, kAnimTimeFrames, 3.0f};
            params.request.time = g_action_blend_time_zero;
        }
    } else if (fn_71010d15b4(Ground_l9e1fd4(self))) {
        params.request.action = 0x135b897efe508968;
    } else {
        params.request.action = 0xa2829c68ac092d1c;
    }
    fn_710098ae04(target, reinterpret_cast<UnkAirRequest_B71a6*>(&params));
    return true;
}
