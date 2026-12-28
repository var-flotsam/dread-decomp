// Unit 2702 (CAIComponent): looks up the actor's animation track, asks the actor's planner (+0x1f0) for a
// move from the actor's position and angle, and applies it when its weight is above epsilon.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAnimationComponent.h"
#include "game/UnkPlannerMove.h"
#include "game/UnkTU2702.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkPlanner_l108004;

struct UnkActor_l108004 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x38[0x1f0 - 0x38 - sizeof(Transform)];
    UnkPlanner_l108004* planner;  // 0x1f0
    u8 pad_0x1f8[0x28];
    UnkAnimationComponent* animation;  // 0x220
};
static_assert(__builtin_offsetof(UnkActor_l108004, planner) == 0x1f0, "planner");
static_assert(__builtin_offsetof(UnkActor_l108004, animation) == 0x220, "animation");

struct UnkAIComponent_l108004 {
    u8 pad_0x0[0x30];
    UnkActor_l108004* actor;  // 0x30
};

struct UnkSteerParams_l108004 {
    u8 pad_0x0[0x54];
    f32 range;  // 0x54
};

UnkPlannerMove_l108004 fn_71010d43f8(UnkPlanner_l108004* planner, void* track, base::math::Vector3 position,
                                     base::math::Vector3 angle, f32 range, f32 limit);
char* fn_71010d457c(char* p0, char* p1);

void fn_7101108004(UnkAIBB_b0144* bb, void* arg) {
    UnkAIComponent_l108004* self = reinterpret_cast<UnkAIComponent_l108004*>(bb);
    f32 range = static_cast<UnkSteerParams_l108004*>(arg)->range;
    void* track = fn_7101177d2c(self->actor->animation, 0xf4061ff25a2163d6ull);
    UnkActor_l108004* actor = self->actor;
    UnkPlannerMove_l108004 move = fn_71010d43f8(actor->planner, track, actor->xform.GetTranslation(),
                                                actor->xform.GetAngle(), range, 3.40282347e+38f);
    if (move.weight > 1.1920929e-07f)
        fn_71010d457c(reinterpret_cast<char*>(self->actor->planner), reinterpret_cast<char*>(&move));
}
