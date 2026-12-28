// CSamusFloorSlideMovementState::CParams unit (unit 1459): on an event of kind 1 the floor slide state reacts
// to the owner's animation tracks: starts the slide's 45/26/flat animation, hands the slide end's movement
// transition on, falls on a fall-init track or checks the slide track.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/AnimTime.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1455.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "types.h"

extern ActionBlendTime g_action_blend_time_default;

struct UnkTrackTime_ovb0021 {
    u64 key;
    u64 time;
};
struct UnkTrackBlend_ovb0021 {
    u32 a, b, c;
};

// What a track request is built from (0x30 bytes): no id, the default time and blend descriptors,
// no flags and an mask of all timeline layers.
struct UnkTrackParams_ovb0021 {
    s64 id;
    UnkTrackTime_ovb0021 time;
    UnkTrackBlend_ovb0021 blend;
    u32 flags;
    u32 mask;

    __attribute__((always_inline)) UnkTrackParams_ovb0021(UnkTrackTime_ovb0021 time_, UnkTrackBlend_ovb0021 blend_, u32 mask_)
        : id(-1), time(time_), blend(blend_), flags(0), mask(mask_) {}
    __attribute__((always_inline)) UnkTrackParams_ovb0021()
        : UnkTrackParams_ovb0021(reinterpret_cast<const UnkTrackTime_ovb0021&>(g_action_blend_time_default),
                                 reinterpret_cast<const UnkTrackBlend_ovb0021&>(g_anim_time_ref_start),
                                 base::global::timeline::AllLayers().bits) {}
};

struct UnkTrackMovement_ovb0021;
const base::reflection::CClass* fn_7100c1b898();  // CCharClassFloorSlideInitTrack::refl_GetClass
UnkTrackParams_ovb0021 fn_7100976944(UnkTrackMovement_ovb0021* self, bool forced);

struct UnkSlideEventPart_l99506c {
    u8 pad_0x0[0x14];
    s32 field_0x14;
};

struct UnkSlideEventObj_l99506c {
    u8 pad_0x0[0x10];
    UnkSlideEventPart_l99506c* field_0x10;
};

struct UnkSlideEvent_l99506c {
    s32 kind;
    UnkSlideEventObj_l99506c* obj;
};

struct UnkSlideOwner_l99506c {
    u8 pad_0x0[0x44];
    u32 field_0x44;
    u8 pad_0x48[0x54 - 0x48];
    u32 field_0x54;
    u8 pad_0x58[0x64 - 0x58];
    u32 field_0x64;
    u8 pad_0x68[0x220 - 0x68];
    UnkAnimationComponent* animation;  // 0x220
};

// A 64-bit word at a 4-byte aligned offset.
typedef u64 UnkU64Align4_l99506c __attribute__((aligned(4)));

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8) with the floor slide's vtable.
struct UnkSlideParams_l99506c {
    void* vtable;
    UnkTrackParams_ovb0021 transition;  // 0x8
    u32 field_0x38;
    UnkU64Align4_l99506c field_0x3c;
    u32 field_0x44;

    UnkSlideParams_l99506c() : vtable(reinterpret_cast<char*>(g_unk_7101a22cb8) + 0x10), transition() {
        field_0x38 = 3;
        field_0x3c = 0;
        field_0x44 = 0;
        vtable = reinterpret_cast<char*>(g_unk_7101a22d18) + 0x10;
    }
};
static_assert(sizeof(UnkSlideParams_l99506c) == 0x48, "layout");

struct UnkAirTarget_B71a6;
struct UnkAirRequest_B71a6;

struct UnkSlideState_l99506c {
    void* vtable;
    UnkAirTarget_B71a6* target;  // 0x8
    u8 pad_0x10[0x20];
    UnkSlideOwner_l99506c* owner;  // 0x30
    UnkTrackMovement_ovb0021* movement;  // 0x38
    u8 pad_0x40[0x198 - 0x40];
    s32 state;  // 0x198
    u8 pad_0x19c[0x1a8 - 0x19c];
    u32 field_0x1a8;
    u32 field_0x1ac;
    u32 field_0x1b0;
};

// Sends an action to one of the animation's tracks, with its mode and mask passed by value.
static inline void SendTrackAction_l99506c(UnkAnimationComponent* animation, u64 hash, u64 kind,
                                           base::reflection::UnkReflTypeIdArg mode,
                                           base::reflection::UnkReflTypeIdArg mask) {
    CAnimationComponent_SendActionToTrack(animation, hash, kind, &mode, &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
}

bool fn_710099d420(UnkSlideState_l99506c* self, const UnkSlideEvent_l99506c* event);
void fn_7100994db8(UnkSlideState_l99506c* self, bool flag);

void fn_710099506c(UnkSlideState_l99506c* self, const UnkSlideEvent_l99506c* event) {
    if (!event->obj || fn_710099d420(self, event) || event->kind != 1 || event->obj->field_0x10->field_0x14 != 0)
        return;

    bool steep = fn_710117b348(self->owner->animation, fn_7100c1a968());
    bool shallow = fn_710117b348(self->owner->animation, fn_7100c1a458());
    if (fn_710117b348(self->owner->animation, fn_7100c1b898())) {
        u64 hash;
        if (steep)
            hash = 0x0eef9df8abc83f91;
        else if (shallow)
            hash = 0x38475ccb7b59dc55;
        else if (fn_7100df5874(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310)))
            hash = 0x55bee0fad10b1233;
        else
            hash = 0x14815282ffd52dbb;
        base::reflection::UnkReflTypeIdArg mode;
        mode.id = 0;
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = base::global::timeline::AllLayers().bits;
        SendTrackAction_l99506c(self->owner->animation, hash, 0xf4061ff25a2163d6, mode, mask);
        self->state = 2;
        UnkSlideOwner_l99506c* owner = self->owner;
        u32 x = owner->field_0x44;
        u32 y = owner->field_0x54;
        u32 z = owner->field_0x64;
        self->field_0x1a8 = x;
        self->field_0x1ac = y;
        self->field_0x1b0 = z;
    } else if (fn_710117b348(self->owner->animation, fn_7100c1ae78())) {
        UnkSlideParams_l99506c params;
        params.transition = fn_7100976944(self->movement, false);
        if (params.transition.id == -1)
            params.transition.id = GameManagerIdTable().field_0x1e50.data->Key();
        params.transition.flags |= 2;
        fn_710098ae04(self->target, reinterpret_cast<UnkAirRequest_B71a6*>(&params));
    } else if (fn_710117b348(self->owner->animation, fn_7100c1b388())) {
        fn_7100994db8(self, false);
    } else if (!fn_710117b348(self->owner->animation, fn_7100cf2ae8())) {
        fn_710117b348(self->owner->animation, fn_7100cf919c());
    }
}
