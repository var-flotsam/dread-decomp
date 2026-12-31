// behaviortree::CGoToSideAction's unit (tools/tu_map.py): the update. Once a side was found, while the
// actor's navigation (+0x298) has a kind-6 path with a goal, the action ends (2) when fn_7100380e48 sends
// it there; otherwise it fails (6).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"
#include "types.h"

struct UnkGoToSideAction_ovb0043;
bool fn_7100380e48(UnkGoToSideAction_ovb0043* self);

struct UnkGoToSidePath_l380f34 {
    u8 pad_0x0[0x10];
    u32 kind;  // +0x10
};

struct UnkGoToSidePathHandle_l380f34 {
    u8 pad_0x0[0x10];
    UnkGoToSidePath_l380f34* target;  // +0x10
};

struct UnkGoToSideRoute_l380f34 {
    UnkGoToSidePathHandle_l380f34* path;  // +0x0
    u8 pad_0x8[0x28];
    void* goal;  // +0x30
};

struct UnkGoToSideNavigation_l380f34 {
    u8 pad_0x0[0xb0];
    UnkGoToSideRoute_l380f34* route;  // +0xb0
};

struct UnkGoToSideAction_l380f34 {
    u8 pad_0x0[0x18];
    UnkActor* actor;  // +0x18
    u8 pad_0x20[0x19];
    bool found;  // +0x39
};

static inline bool GoesToSide_7100380f34(UnkGoToSideAction_l380f34* self) {
    UnkGoToSideNavigation_l380f34* navigation = static_cast<UnkGoToSideNavigation_l380f34*>(self->actor->field_0x298);
    if (!self->found || !navigation)
        return false;
    UnkGoToSideRoute_l380f34* route = navigation->route;
    UnkGoToSidePathHandle_l380f34* handle = route->path;
    if (!handle || !handle->target || handle->target->kind != 6 || !route->goal)
        return false;
    return fn_7100380e48(reinterpret_cast<UnkGoToSideAction_ovb0043*>(self));
}

u32 fn_7100380f34(UnkGoToSideAction_l380f34* self) {
    return GoesToSide_7100380f34(self) ? 2 : 6;
}
