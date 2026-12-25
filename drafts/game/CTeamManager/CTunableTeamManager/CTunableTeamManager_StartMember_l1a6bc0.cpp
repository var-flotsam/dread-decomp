// CTeamManager::CTunableTeamManager's unit: starts a member's AI component on a target and, when it took it,
// flags the member's node in the member list if the component is now doing something for the team.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2702.h"
#include "types.h"

struct UnkCancelOwner_ovb0128;

struct UnkTeamAI_l1a6bc0 {
    u8 pad_0x0[0x1148];
    void* field_0x1148;  // what it is doing for the team
};

struct UnkTeamActor_l1a6bc0 {
    u8 pad_0x0[0x240];
    UnkTeamAI_l1a6bc0* ai;  // 0x240
};

struct UnkTeamTarget_l1a6bc0 {
    u8 pad_0x0[0x20];
    void* field_0x20;
};

struct UnkTeamHandle_l1a6bc0 {
    u8 pad_0x0[0x10];
    UnkTeamActor_l1a6bc0* target;  // 0x10
};

struct UnkTeamNode_l1a6bc0 {
    UnkTeamHandle_l1a6bc0* handle;
    f32 value;
    bool flag;
    UnkTeamNode_l1a6bc0* next;  // 0x10

    UnkTeamActor_l1a6bc0* Target() const { return handle ? handle->target : nullptr; }
};

struct UnkTeamList_l1a6bc0 {
    void** vtable;
    u32 count;
    UnkTeamNode_l1a6bc0* head;  // 0x10
};

bool fn_71011a6bc0(char* instance, UnkCancelOwner_ovb0128* owner, void* target) {
    UnkTeamList_l1a6bc0* members = reinterpret_cast<UnkTeamList_l1a6bc0*>(instance);
    UnkTeamActor_l1a6bc0* actor = reinterpret_cast<UnkTeamActor_l1a6bc0*>(owner);
    bool started = false;
    if (target && static_cast<UnkTeamTarget_l1a6bc0*>(target)->field_0x20) {
        UnkTeamAI_l1a6bc0* ai = actor ? actor->ai : nullptr;
        if (ai)
            started = fn_710110592c(reinterpret_cast<char*>(ai), static_cast<char*>(target));
    }
    if (started && !members->head)
        return true;
    // Flags the member when its AI component is now doing something for the team.
    for (UnkTeamNode_l1a6bc0** link = &members->head; started && *link; link = &(*link)->next) {
        UnkTeamNode_l1a6bc0* n = *link;
        if (n->Target() != actor)
            continue;
        UnkTeamActor_l1a6bc0* member = n->handle->target;
        if (member->ai && member->ai->field_0x1148) {
            n->flag = true;
            break;
        }
    }
    return started;
}
