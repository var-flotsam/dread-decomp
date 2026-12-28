// CVulkranAIComponent unit: when its timer runs out, plays one of two actions depending on whether the actor
// it acts against is behind the owner, and in that case steers the owner the other way.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CFrozenComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkTU1730.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

struct UnkVulkranAnim_l6dc258 {
    u8 pad_0x0[0x30];
    u64 id;
};

struct UnkVulkranAction_l6dc258 {
    UnkVulkranAnim_l6dc258* anim;
};

struct UnkVulkranTimer_l6dc258 {
    void* data;
    bool enabled;
    u8 pad_0x9[3];
    f32 time;
};

struct UnkVulkranAI_l6dc258 {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[5];
    bool done;  // 0x3d
    u8 pad_0x3e[0x146c8 - 0x3e];
    UnkVulkranTimer_l6dc258 timer;  // 0x146c8
};

// The action when the target is ahead, and when it is behind.
char* fn_71006dabc0();
char* fn_71006dabcc();

struct UnkVulkranAim_l6dc258 {
    base::math::CVector3D dir = {0.0f, 0.0f, 0.0f};
    bool set = false;
};

struct UnkVulkranParams_l6dc258 {
    void** vtable = g_unk_7101a24b58 + 2;
    UnkVulkranAim_l6dc258 aim;  // 0x8
    u32 field_0x18;
    bool field_0x1c = false;
    u64 field_0x20 = 0;
    u64 field_0x28 = 0;
    bool field_0x30 = false;
    u32 field_0x34 = 0;

    // Where to look.
    void SetDirection(const base::math::CVector3D& dir) {
        aim.dir = dir;
        aim.set = true;
    }
};

static inline base::math::CVector3D Pos_l6dc258(const UnkActor* actor) {
    return {actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

static inline base::math::CVector3D Front_l6dc258(const UnkActor* actor) {
    const base::math::Matrix44& m =
        fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
    return {m.m[2], m.m[6], m.m[10]};
}

void fn_71006dc258(UnkVulkranAI_l6dc258* self, f32 dt) {
    if (!self->timer.enabled)
        return;
    UnkVulkranTimer_l6dc258& timer = self->timer;
    if (!(timer.time > 0.001f))
        return;
    if (self->owner->field_0x2c8 && fn_71007f9f20(self->owner->field_0x2c8))
        return;
    timer.time -= dt;
    if (!(timer.time < 0.001f))
        return;

    bool behind = false;
    if (fn_7100d7c990(self->owner)) {
        base::math::CVector3D front = Front_l6dc258(self->owner);
        UnkActor* target = fn_7100d7c990(self->owner);
        behind = base::math::Dot(front, Pos_l6dc258(target) - Pos_l6dc258(self->owner)) < -0.001f;
    }
    typedef UnkVulkranAction_l6dc258* (*Get)(void*);
    UnkVulkranAction_l6dc258* action;
    if (behind)
        action = reinterpret_cast<Get>(&fn_71006dabcc)(timer.data);
    else
        action = reinterpret_cast<Get>(&fn_71006dabc0)(timer.data);

    if (self->owner->field_0x220)
        UnkSendAction(self->owner->field_0x220, action->anim->id, 0xf4061ff25a2163d6, 2,
                      base::global::timeline::AllLayers().bits);

    if (behind && self->owner->field_0x298) {
        UnkVulkranParams_l6dc258 params;
        params.SetDirection(-Front_l6dc258(self->owner));
        fn_71006f4b0c(self->owner->field_0x298, &params, 0);
    }
    self->done = true;
}
