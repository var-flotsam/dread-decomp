// CTakumakuDashAttack's unit: ends the dash. Counts down how long the target may stay behind or be missing, picks
// the stopping action (turning or not) once it is time or the wall is near, plays it and, when it turns, faces the
// navigation the other way. Whether the dash ended.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CTakumakuAIComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU2702.h"
#include "game/UnkTakumakuDir_b58.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game/nn/time.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::global::CStrId;
using base::global::timeline::AllLayers;
using base::reflection::ReflectedObject;

struct UnkTakumakuDash_ovb0135;
struct UnkTakumakuEntry_b58;

// The AI component's stopping actions, turning (d3fb4) and not (d3f5c), and the ways they take.
UnkTakumakuEntry_b58** fn_71006d3fb4(void*);
const CStrId* fn_71006d3f5c(UnkTakumakuAI_ovb0135* ai);
f32 fn_71006d406c(UnkTakumakuAI_ovb0135* ai);
f32 fn_71006d400c(UnkTakumakuAI_ovb0135* ai);
// Whether the dash would run into something.
struct UnkTakumakuDashOverlap;
bool fn_71006d0078(UnkTakumakuDashOverlap* self);

// A direction that may be unset: its value and flag.
struct UnkOptDir_l6cf55c {
    UnkTakumakuDir_b58 value;
    bool set;

    UnkOptDir_l6cf55c() {
        value.x = 0.0f;
        value.y = 0.0f;
        value.z = 0.0f;
        set = false;
    }
};

// The block handed to the navigation (fn_71006f4b0c) to turn it.
struct UnkNavTurnParams_l6cf55c {
    void** vtable;
    UnkOptDir_l6cf55c view;  // 0x8
    u32 field_0x18;
    bool field_0x1c;
    u64 field_0x20;
    u64 field_0x28;
    bool field_0x30;
    u32 kind;  // 0x34

    UnkNavTurnParams_l6cf55c()
        : vtable(g_unk_7101a24b58 + 2), view(), field_0x1c(false), field_0x20(0), field_0x28(0), field_0x30(false),
          kind(0) {}
};
static_assert(__builtin_offsetof(UnkNavTurnParams_l6cf55c, kind) == 0x34, "layout");

struct UnkTakumakuCharClass_l6cf55c {
    u8 pad_0x0[0x648];
    f32 max_distance;    // 0x648
    f32 max_time_behind;   // 0x64c
    f32 max_time_missing;  // 0x650
};

struct UnkTakumakuAI_l6cf55c {
    u8 pad_0x0[0x121e];
    bool has_target;  // 0x121e
    u8 pad_0x121f[0x1610 - 0x121f];
    ReflectedObject* char_class;  // 0x1610
    u8 pad_0x1618[0x14699 - 0x1618];
    bool has_target_point;  // 0x14699

    UnkTakumakuAI_ovb0135* Base() { return reinterpret_cast<UnkTakumakuAI_ovb0135*>(this); }
};

struct UnkTakumakuStop_l6cf55c {
    void** vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x20];
    UnkTakumakuAI_l6cf55c* ai;  // 0x30
    u8 pad_0x38[0x2c];
    bool behind;  // 0x64
    u8 pad_0x65[3];
    f32 distance;      // 0x68
    f32 behind_time;   // 0x6c
    f32 missing_time;  // 0x70
    u8 pad_0x74[2];
    bool must_stop;  // 0x76
};
static_assert(__builtin_offsetof(UnkTakumakuStop_l6cf55c, must_stop) == 0x76, "layout");

struct UnkTrackEntry_l6cf55c {
    u8 pad_0x0[0x170];
    u8 tracks[1];  // 0x170
};

// Whether the entry has a track of class `cls`.
static inline bool HasTrack(UnkTrackEntry_l6cf55c* entry, const base::reflection::CClass* cls) {
    return fn_710006ba58(entry->tracks, cls);
}

static inline UnkAnimationComponent* Animation(UnkActor* owner) {
    return owner ? static_cast<UnkAnimationComponent*>(owner->field_0x220) : nullptr;
}

static inline void* Navigation(UnkActor* owner) {
    return owner ? owner->field_0x298 : nullptr;
}

// The AI's character class when it is a Takumaku's.
static inline UnkTakumakuCharClass_l6cf55c* CharClass(UnkTakumakuAI_l6cf55c* ai) {
    ReflectedObject* char_class = ai ? ai->char_class : nullptr;
    return char_class && fn_710009d50c(char_class->refl_GetDynamicClass(), fn_71006d2174())
               ? reinterpret_cast<UnkTakumakuCharClass_l6cf55c*>(char_class)
               : nullptr;
}

// The stopping action, turning or not.
static inline const CStrId& StopAction(UnkTakumakuStop_l6cf55c* self, bool turning) {
    return turning ? *reinterpret_cast<const CStrId*>(fn_71006d3fb4(self->ai)) : *fn_71006d3f5c(self->ai->Base());
}

// The direction for the navigation, by the side the owner faces.
static inline const UnkTakumakuDir_b58& Facing(UnkActor* owner) {
    return fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(owner->field_0x38)).m[2] >= 0.0f
               ? g_unk_710164a7ac
               : g_unk_710164a7a0;
}

// Picks the stop when the room left ahead (`room`) is short enough for it. False when there is more room, or,
// against a target without a point of its own, when fn_71006d0078 answers true with over 30 left.
static inline bool StopForRoom(UnkTakumakuStop_l6cf55c* self, const f32& room, CStrId& action) {
    if (self->behind && fn_71006d44a0(self->ai) && room < fn_71006d406c(self->ai->Base()) + 10.0f)
        action = StopAction(self, true);
    else if (room < fn_71006d400c(self->ai->Base()) + 10.0f)
        action = StopAction(self, false);
    else
        return false;
    return !(self->ai->has_target && !self->ai->has_target_point && room > 30.0f &&
             fn_71006d0078(reinterpret_cast<UnkTakumakuDashOverlap*>(self)));
}

bool fn_71006cf55c(UnkTakumakuDash_ovb0135* attack, f32 dt) {
    UnkTakumakuStop_l6cf55c* self = reinterpret_cast<UnkTakumakuStop_l6cf55c*>(attack);
    UnkTakumakuCharClass_l6cf55c* char_class = CharClass(self->ai);
    UnkAnimationComponent* animation = Animation(self->owner);
    void* navigation = Navigation(self->owner);
    if (!char_class)
        return false;

    if (self->behind) {
        if (self->behind_time > 0.0f)
            self->behind_time -= dt;
    } else {
        self->behind_time = char_class->max_time_behind;
    }
    if (self->ai->has_target) {
        if (!self->ai->has_target_point)
            self->missing_time = char_class->max_time_missing;
    } else if (self->missing_time > 0.0f) {
        self->missing_time -= dt;
    }

    f32 room = -1.0f;
    if (!fn_71010fc68c(reinterpret_cast<UnkGoliathAI_b58a3*>(self->ai), &room))
        room = 0.0f;

    bool ended = true;
    CStrId action(CStrId::Empty());
    if (self->behind &&
        (self->behind_time < 0.001f || __builtin_fabsf(self->distance) > char_class->max_distance)) {
        action = StopAction(self, fn_71006d44a0(self->ai));
    } else if (self->must_stop) {
        action = StopAction(self, fn_71006d44a0(self->ai) && self->behind);
    } else if (!StopForRoom(self, room, action)) {
        if (self->missing_time < 0.001f)
            action = StopAction(self, false);
        else
            ended = false;
    }

    if (ended && action.data != &g_string_pool->empty && animation && !fn_710117ae38(animation, action.data->Key(), false) &&
        UnkSendAction(animation, action.data->Key(), 0xf4061ff25a2163d6, 0, AllLayers().bits)) {
        auto* track = static_cast<UnkTrackEntry_l6cf55c*>(fn_7101176d34(
            reinterpret_cast<UnkStruct_7101176ea8*>(animation), reinterpret_cast<void*>(action.data->Key())));
        if (track) {
            bool turns = HasTrack(track, fn_7100d2b3a8());
            if (navigation && turns) {
                UnkNavTurnParams_l6cf55c params;
                params.view.value = Facing(self->owner);
                params.view.set = true;
                fn_71006f4b0c(navigation, &params, 0);
            }
        }
    }
    return ended;
}
