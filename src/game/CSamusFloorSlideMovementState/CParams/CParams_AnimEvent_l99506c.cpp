// CSamusFloorSlideMovementState (unit 1459): on an event of kind 1 starts the slide's next animation, asks the
// movement for the slide end's action, or falls, by the track now playing.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/CCharacterMovement.h"
#include "game/CSamusFloorSlideMovementState/CParams.h"
#include "game/UnkActionSend.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1455.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "types.h"

// TActionInsertFlagset with an assignment of its own, so that a request's assignment copies its two flag
// sets one by one after the block of plain members.
struct UnkInsertFlags_l99506c {
    u32 bits;

    explicit UnkInsertFlags_l99506c(u32 bits_) : bits(bits_) {}
    UnkInsertFlags_l99506c(const UnkInsertFlags_l99506c& other) = default;
    UnkInsertFlags_l99506c& operator=(const UnkInsertFlags_l99506c& other) {
        bits = other.bits;
        return *this;
    }
};

// ActionInsertRequest with those flag sets.
struct UnkInsertRequest_l99506c {
    s64 action;                          // 0x0
    ActionBlendTime time;                // 0x8
    AnimTimeRef start;                   // 0x18
    UnkInsertFlags_l99506c insertFlags;  // 0x24
    UnkInsertFlags_l99506c layers;       // 0x28

    UnkInsertRequest_l99506c(ActionBlendTime time_, AnimTimeRef start_, u32 layers_)
        : action(-1), time(time_), start(start_), insertFlags(0), layers(layers_) {}
};
static_assert(sizeof(UnkInsertRequest_l99506c) == sizeof(ActionInsertRequest), "layout");

// The default request: no action, the default time and start, no insert flags and the mask of all timeline
// layers.
static inline UnkInsertRequest_l99506c DefaultRequest_l99506c() {
    return UnkInsertRequest_l99506c(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                    base::global::timeline::AllLayers().bits);
}

// A 64-bit word at a 4-byte aligned offset.
typedef u64 UnkU64Align4_l99506c __attribute__((aligned(4)));

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), given the vtable of the state it asks for.
struct UnkParams_l99506c {
    void* vtable;
    UnkInsertRequest_l99506c request;  // 0x8
    u32 field_0x38;
    UnkU64Align4_l99506c field_0x3c;
    u32 field_0x44;

    explicit UnkParams_l99506c(void* state_vtable)
        : vtable(reinterpret_cast<char*>(g_unk_7101a22cb8) + 0x10), request(DefaultRequest_l99506c()) {
        field_0x38 = 3;
        field_0x3c = 0;
        field_0x44 = 0;
        vtable = state_vtable;
    }
};
static_assert(sizeof(UnkParams_l99506c) == 0x48, "layout");

struct UnkSlideEventPart_l99506c {
    u8 pad_0x0[0x14];
    s32 field_0x14;
};

struct UnkSlideEventObj_l99506c {
    u8 pad_0x0[0x10];
    UnkSlideEventPart_l99506c* part;  // 0x10
};

struct UnkSlideEvent_l99506c {
    s32 kind;
    UnkSlideEventObj_l99506c* obj;  // 0x8
};

struct UnkSlideOwner_l99506c {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0x54 - 0x48];
    f32 y;  // 0x54
    u8 pad_0x58[0x64 - 0x58];
    f32 z;  // 0x64
    u8 pad_0x68[0x220 - 0x68];
    UnkAnimationComponent* animation;  // 0x220

    base::math::CVector3D Position() const { return base::math::CVector3D{x, y, z}; }
};

struct UnkSlideState_l99506c {
    void* vtable;
    UnkAirTarget_B71a6* target;  // 0x8
    u8 pad_0x10[0x20];
    UnkSlideOwner_l99506c* owner;        // 0x30
    UnkTrackMovement_ovb0021* movement;  // 0x38
    u8 pad_0x40[0x198 - 0x40];
    s32 mode;  // 0x198
    u8 pad_0x19c[0x1a8 - 0x19c];
    base::math::CVector3D start_position;  // 0x1a8
};
static_assert(__builtin_offsetof(UnkSlideState_l99506c, start_position) == 0x1a8, "layout");

struct UnkGroundState_l99;
struct UnkGroundEvent_l99d420;
struct UnkSlideState_ovb0004;
bool fn_710099d420(UnkGroundState_l99* self, const UnkGroundEvent_l99d420* event);

void fn_710099506c(UnkSlideState_l99506c* self, const UnkSlideEvent_l99506c* event) {
    if (!event->obj)
        return;
    if (fn_710099d420(reinterpret_cast<UnkGroundState_l99*>(self),
                      reinterpret_cast<const UnkGroundEvent_l99d420*>(event)))
        return;
    if (event->kind != 1 || event->obj->part->field_0x14 != 0)
        return;

    bool slide45 = fn_710117b348(self->owner->animation, fn_7100c1a968());
    bool slide26 = fn_710117b348(self->owner->animation, fn_7100c1a458());
    if (fn_710117b348(self->owner->animation, fn_7100c1b898())) {
        const bool sliding = slide45 | slide26;
        u64 action = slide45 ? 0x0eef9df8abc83f91 : 0x38475ccb7b59dc55;
        if (!sliding)
            action = fn_7100df5874(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310)) ? 0x55bee0fad10b1233
                                                                                  : 0x14815282ffd52dbb;
        UnkSendAction(self->owner->animation, action, 0xf4061ff25a2163d6, 0, base::global::timeline::AllLayers().bits);
        self->mode = 2;
        self->start_position = self->owner->Position();
    } else if (fn_710117b348(self->owner->animation, fn_7100c1ae78())) {
        UnkParams_l99506c params(reinterpret_cast<char*>(g_unk_7101a22d18) + 0x10);
        const ActionInsertRequest& request = fn_7100976944(self->movement, false);
        params.request = reinterpret_cast<const UnkInsertRequest_l99506c&>(request);
        if (params.request.action == -1)
            params.request.action = GameManagerIdTable().field_0x1e50.data->Key();
        params.request.insertFlags.bits |= 2;
        fn_710098ae04(self->target, reinterpret_cast<UnkAirRequest_B71a6*>(&params));
    } else if (fn_710117b348(self->owner->animation, fn_7100c1b388())) {
        fn_7100994db8(reinterpret_cast<UnkSlideState_ovb0004*>(self), false);
    } else if (!fn_710117b348(self->owner->animation, fn_7100cf2ae8())) {
        fn_710117b348(self->owner->animation, fn_7100cf919c());
    }
}
