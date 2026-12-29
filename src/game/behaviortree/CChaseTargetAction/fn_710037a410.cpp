// Constructor of an object derived from fn_7100393e68's: sets its vtable, clears its members and sets
// a few flags and sentinel values (-1 for an index and a float pair). The same initialisation as
// fn_710037ca84, without the call that one finishes in.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBehaviorTree.h"
#include "game/behaviortree/CChaseTargetAction.h"
#include "reflected/behaviortree/CChaseTargetAction.h"
#include "types.h"

typedef u64 u64_a4 __attribute__((aligned(4)));

// Only the vtable is named; the stores that span several members are addressed by offset. It stays a separate view
// of the node (deriving from UnkBehaviorTreeNodeBase reorders the zero stores), hence the cast at the call.
struct UnkNode_37a410 {
    void** vtable;
};


template <class T>
static inline void St(UnkNode_37a410* self, u32 off, T value) {
    *reinterpret_cast<T*>(reinterpret_cast<char*>(self) + off) = value;
}

void fn_710037a410(UnkNode_37a410* self) {
    fn_7100393e68(reinterpret_cast<UnkBehaviorTreeNodeBase*>(self));
    self->vtable = g_unk_7101a25a60 + 2;
    St<u64_a4>(self, 0x2c, 0);
    St<u64_a4>(self, 0x34, 0);
    St<u64_a4>(self, 0x3c, 0);
    St<u64_a4>(self, 0x42, 0);
    auto* action = reinterpret_cast<behaviortree::CChaseTargetAction*>(self);
    action->bAccessibleIfReachable = true;
    action->fTargetAccesibleMaxHeight = -1.0f;
    action->bCheckTargetAccesibleStandingAbovePath = false;
    action->bGotoMovingIfNotInFrustum = false;
    action->bAllowTargetToJumpOver = true;
    action->state_time = 0.0f;
    action->state = 0;
    action->reached_distance = 0.0f;
    __builtin_memset(&action->fMovingToIdleLimitsOffset, 0, 7);
    action->min_distance = -1.0f;
    action->max_distance = -1.0f;
    action->target_accessible = false;
    action->obstacle_hit.object = nullptr;
    action->obstacle_hit.field_0x8 = nullptr;
    action->obstacle_hit.field_0x10 = -1;
    St<u64_a4>(self, 0x8c, 0);
    St<u64_a4>(self, 0x94, 0);
    St<u64_a4>(self, 0x9c, 0);
    St<u64_a4>(self, 0xa4, 0);
    St<u64_a4>(self, 0xac, 0);
    St<u64_a4>(self, 0xb4, 0);
    action->chase_offset.x = 0.0f;
    action->chase_offset.y = 0.0f;
    action->chase_offset.z = 0.0f;
    action->min_free_distance = -1.0f;
    action->chase_point.x = 0.0f;
    action->chase_point.y = 0.0f;
    action->chase_point.z = 0.0f;
}
