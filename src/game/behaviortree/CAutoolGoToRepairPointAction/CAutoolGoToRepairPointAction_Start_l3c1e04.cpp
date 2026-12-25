// behaviortree::CAutoolGoToRepairPointAction: sends the owner's animation the action at +0x3a8, listens to it
// and resets the autool's entry at the "v3WaypointPos" point.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/UnkTU1730.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/behaviortree/CBehavior.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

struct UnkAutoolB56;
bool CAutoolAIComponent_ResetEntryAtPoint(UnkAutoolB56* self, const CVector3D& pos);

char* fn_71003c29e8(char* p0, char* p1);

struct UnkAutoolOwner_l3c1e04 {
    u8 pad_0x0[0x220];
    UnkWeakTarget* field_0x220;
    u8 pad_0x228[0x18];
    ReflectedObject* field_0x240;
};

// A listener on an animation: the callback with its context, and the weak handle of what it listens to.
struct UnkAutoolLink_l3c1e04 {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
    UnkWeakRef ref;  // 0x18

    // Stops listening to the animation the handle points at, and drops the handle.
    void Detach() {
        if (WeakHandle* handle = ref.handle) {
            if (UnkWeakTarget* target = handle->target)
                fn_710117b3f0(target, this);
            ResetRef(&ref.handle);
        }
    }
    // Listens to `animation` instead.
    void Attach(UnkWeakTarget* animation) {
        Detach();
        fn_7100316018(animation, &ref);
        fn_710117b3e8(ref.handle ? ref.handle->target : nullptr, this);
    }
};

struct UnkAutoolGoToRepairPoint_l3c1e04 {
    u8 pad_0x0[0x18];
    UnkAutoolOwner_l3c1e04* owner;
    u8 pad_0x20[0x380 - 0x20];
    UnkAutoolLink_l3c1e04 link;  // 0x380
    u8 pad_0x3a0[0x8];
    u64 field_0x3a8;
};
static_assert(__builtin_offsetof(UnkAutoolGoToRepairPoint_l3c1e04, field_0x3a8) == 0x3a8, "layout");

void fn_71003c1e04(UnkAutoolGoToRepairPoint_l3c1e04* self) {
    ReflectedObject* object = self->owner->field_0x240;
    if (!object)
        return;
    UnkAutoolB56* ai = fn_710009d50c(object->refl_GetDynamicClass(), fn_71003c2a94())
                           ? reinterpret_cast<UnkAutoolB56*>(object)
                           : nullptr;
    if (!ai)
        return;
    UnkWeakTarget* animation = self->owner->field_0x220;
    if (!animation)
        return;

    const u64 hash = self->field_0x3a8;
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 0;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_default, &g_anim_time_ref_start,
                  &mask);

    self->link.context = self;
    self->link.callback = reinterpret_cast<void (*)()>(fn_71003c29e8);
    self->link.Attach(animation);

    CVector3D pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    {
        CStrId key("v3WaypointPos", true);
        CBehavior_LoadVector3DValue(reinterpret_cast<UnkSelf*>(self), &key, &pos);
    }
    CAutoolAIComponent_ResetEntryAtPoint(ai, pos);
}
