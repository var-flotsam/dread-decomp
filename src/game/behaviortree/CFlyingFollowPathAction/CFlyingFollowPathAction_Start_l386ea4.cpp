// behaviortree::CFlyingFollowPathAction's unit (tools/tu_map.py unit 484): the start. After the base start it
// asks for the patrol animation when the action sets one, takes the path of the AI's link, and hands the AI's
// navigation a follow-path request: of kind 4, with the enemy movement's limits, when +0x72 is set, else of kind 2.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAIComponent.h"
#include "game/UnkBreakableTarget.h"
#include "game/UnkFollowPathRequest.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU365.h"
#include "game/behaviortree/CBehavior.h"
#include "game/behaviortree/CGoToWallFronPathAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector3D;
using base::reflection::ReflectedObject;

struct UnkRouteAI_l0fe334;
void fn_71010fe334(UnkRouteAI_l0fe334* self);
void fn_7100387f88(char* p0);

// The request of kind 4 (vtable g_unk_7101a264a8).
struct UnkFlyRequest4_l386ea4 : UnkFollowPathRequest {
    UnkRequestValue<f32> field_0x108;
    f32 field_0x110;
    bool has_0x110;
    UnkRequestValue<bool> field_0x115;
    UnkRequestValue<bool> field_0x117;
    UnkRequestValue<bool> field_0x119;
    UnkRequestValue<f32> field_0x11c;
    f32 field_0x124;
    bool has_0x124;
    UnkRequestValue<bool> field_0x129;
    UnkRequestValue<f32> field_0x12c;
    f32 field_0x134;
    bool has_0x134;
    UnkRequestValue<bool> field_0x139;
    UnkRequestValue<bool> field_0x13b;
    UnkRequestValue<f32> field_0x140;
    f32 field_0x148;
    bool has_0x148;
    UnkRequestValue<bool> field_0x14d;
    UnkRequestValue<bool> field_0x14f;
    UnkRequestValue<f32> field_0x154;
    UnkRequestValue<f32> field_0x15c;
    f32 field_0x164;
    bool has_0x168;
    UnkRequestValue<f32> field_0x16c;

    UnkFlyRequest4_l386ea4() {
        vtable = g_unk_7101a264a8 + 0x10;
        field_0x108.has = false;
        has_0x110 = false;
        field_0x115.has = false;
        field_0x117.has = false;
        field_0x119.has = false;
        field_0x11c.has = false;
        has_0x124 = false;
        field_0x129.has = false;
        field_0x12c.has = false;
        has_0x134 = false;
        field_0x139.has = false;
        field_0x13b.has = false;
        field_0x140.has = false;
        has_0x148 = false;
        field_0x14d.has = false;
        field_0x14f.has = false;
        field_0x154.has = false;
        field_0x15c.has = false;
        has_0x168 = false;
        field_0x16c.has = false;
    }
};

struct UnkFlyingTrackName_l386ea4 {
    u8 pad_0x0[0x30];
    u64 key;  // 0x30
};

struct UnkFlyingTrack_l386ea4 {
    u8 pad_0x0[0x38];
    UnkFlyingTrackName_l386ea4* name;  // 0x38
};

struct UnkFlyingMovement_l386ea4 : ReflectedObject {
    u8 pad_0x8[0x134];
    f32 field_0x13c;
    f32 field_0x140;
};

struct UnkFlyingNavClass_l386ea4 : ReflectedObject {
    u8 pad_0x8[0x6c];
    bool field_0x74;
};

// The movement component: its char class and a direction.
struct UnkFlyingMover_l386ea4 {
    u8 pad_0x0[0x10];
    ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0x58];
    CVector3D direction;  // 0x70
};

struct UnkFlyingNavigation_l386ea4 {
    u8 pad_0x0[0x10];
    ReflectedObject* char_class;  // 0x10
};

struct UnkFlyingPathHolder_l386ea4 {
    u8 pad_0x0[0x30];
    u8 path[8];  // 0x30
};

struct UnkFlyingAI_l386ea4 {
    u8 pad_0x0[0x1350];
    u8 part[0x68];   // 0x1350, what fn_71002a76a4 takes
    u32 path_index;  // 0x13b8
};
static_assert(__builtin_offsetof(UnkFlyingAI_l386ea4, path_index) == 0x13b8, "layout");

struct UnkFlyingActor_l386ea4 {
    u8 pad_0x0[0x218];
    UnkFlyingMover_l386ea4* movement;  // 0x218
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x18];
    UnkFlyingAI_l386ea4* ai;  // 0x240
};
static_assert(__builtin_offsetof(UnkFlyingActor_l386ea4, ai) == 0x240, "layout");

struct UnkFlyingFollow_l386ea4 {
    u8 pad_0x0[0x18];
    UnkFlyingActor_l386ea4* actor;  // 0x18
    u8 pad_0x20[0x10];
    u8* path;        // 0x30
    u32 path_index;  // 0x38
    f32 fAcceleration;
    f32 speed;
    f32 fHareDistance;
    bool field_0x48;
    u8 pad_0x49[7];
    bool field_0x50;  // whether the track is on the action's animation
    bool field_0x51;
    u8 pad_0x52[6];
    UnkFlyingTrackName_l386ea4* name;  // 0x58
    UnkRequestCallback callback;       // 0x60
    bool finished;                     // 0x70
    bool bShouldSetPatrolAnim;
    bool field_0x72;  // whether the request is of kind 4
    u8 pad_0x73;
    bool field_0x74;  // whether the request takes the movement's direction
    u8 pad_0x75[3];
    f32 elapsed;  // 0x78
};
static_assert(__builtin_offsetof(UnkFlyingFollow_l386ea4, elapsed) == 0x78, "layout");

// The direction is taken by value.
static inline void SetDirection_l386ea4(UnkRequestVector& to, CVector3D direction) {
    reinterpret_cast<CVector3D&>(to.value) = direction;
    to.has = true;
}

void fn_7100386ea4(UnkFlyingFollow_l386ea4* self) {
    base::reflection::UnkReflTypeIdArg mode;
    base::reflection::UnkReflTypeIdArg mask;
    fn_7100394bd0(reinterpret_cast<UnkStruct_0x68*>(self));
    self->finished = false;
    self->elapsed = 0.0f;
    UnkAnimationComponent* animation = self->actor->animation;
    self->field_0x50 = true;
    if (animation && self->bShouldSetPatrolAnim) {
        u64 key = self->name->key;
        mode.id = 0;
        mask.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation, key, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_default,
                                              &g_anim_time_ref_start, &mask);
        auto* track = static_cast<UnkFlyingTrack_l386ea4*>(fn_7101177d2c(animation, 0xf4061ff25a2163d6));
        self->field_0x50 = track->name == self->name;
    }

    UnkFlyingAI_l386ea4* ai = self->actor->ai;
    if (!ai)
        return;
    auto* navigation =
        reinterpret_cast<UnkFlyingNavigation_l386ea4*>(fn_71010fccf8(reinterpret_cast<UnkAIComponent*>(ai)));
    UnkFlyingNavClass_l386ea4* nav_class = nullptr;
    if (navigation) {
        if (ReflectedObject* object = navigation->char_class)
            nav_class = static_cast<UnkFlyingNavClass_l386ea4*>(
                fn_710009d50c(object->refl_GetDynamicClass(), fn_71006f5fbc()) ? object : nullptr);
    }
    UnkFlyingMover_l386ea4* mover = self->actor->movement;
    if (!mover)
        return;
    ReflectedObject* object = mover->char_class;
    if (!object)
        return;
    bool is_movement = fn_710009d50c(object->refl_GetDynamicClass(), fn_710095629c());
    auto* movement = static_cast<UnkFlyingMovement_l386ea4*>(is_movement ? object : nullptr);
    if (!nav_class || !is_movement)
        return;

    fn_71010fe334(reinterpret_cast<UnkRouteAI_l0fe334*>(ai));
    UnkBreakableTarget* link = *fn_71002a76a4(reinterpret_cast<UnkBreakablePart*>(ai->part));
    if (link && link->field_0x10) {
        auto* holder = fn_7100382150(reinterpret_cast<UnkActor*>(link->field_0x10));
        self->path = reinterpret_cast<UnkFlyingPathHolder_l386ea4*>(holder)->path;
        self->path_index = ai->path_index;
    }
    if (self->field_0x72) {
        UnkFlyRequest4_l386ea4 request;
        request.kind = 4;
        request.path.Set(reinterpret_cast<u64>(self->path));
        self->callback.context = self;
        self->callback.function = reinterpret_cast<void*>(fn_7100387f88);
        request.path_index.Set(self->actor->ai->path_index);
        request.speed.Set(self->speed);
        request.acceleration.Set(self->fAcceleration);
        request.field_0x139.Set(true);
        request.field_0x13b.Set(true);
        request.field_0x148 = movement->field_0x140;
        request.has_0x148 = true;
        request.field_0x140.Set(movement->field_0x13c);
        request.hare_distance.Set(self->fHareDistance);
        request.field_0x164 = self->fHareDistance;
        request.has_0x168 = true;
        request.field_0x93.Set(self->field_0x51);
        request.field_0x105.Set(nav_class->field_0x74);
        fn_71006f4b0c(navigation, &request, 1);
    } else {
        UnkFollowPathRequest request;
        request.kind = 2;
        self->callback.context = self;
        self->callback.function = reinterpret_cast<void*>(fn_7100387f88);
        request.path.Set(reinterpret_cast<u64>(self->path));
        request.path_index.Set(self->actor->ai->path_index);
        request.speed.Set(self->speed);
        request.hare_distance.Set(self->fHareDistance);
        request.acceleration.Set(self->fAcceleration);
        request.field_0x101.Set(self->field_0x48);
        if (self->field_0x74) {
            SetDirection_l386ea4(request.direction, mover->direction);
        }
        request.field_0x105.Set(nav_class->field_0x74);
        request.callback = self->callback;
        request.has_callback = true;
        request.field_0x93.Set(self->field_0x51);
        fn_71006f4b0c(navigation, &request, 1);
    }
}
