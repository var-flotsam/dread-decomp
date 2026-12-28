// CTeamManager::CTunableTeamManager unit: the value a list keeps for an entity, found through each
// node's weak reference (a block whose +0x10 is the target), or FLT_MAX when absent.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cfloat>

#include "types.h"

struct UnkTeamRefBlock {
    u8 unk_0x0[0x10];
    void* target;
};

struct UnkTeamNode_CTeamManager_FindValue {
    UnkTeamRefBlock* ref;
    f32 value;
    UnkTeamNode_CTeamManager_FindValue* next;
};

struct UnkTeamList_011a76ec {
    u8 unk_0x0[0x10];
    UnkTeamNode_CTeamManager_FindValue* head;
};

f32 CTeamManager_FindMemberValue(const UnkTeamList_011a76ec* self, const void* target) {
    for (UnkTeamNode_CTeamManager_FindValue* n = self->head; n != nullptr; n = n->next) {
        void* t = n->ref != nullptr ? n->ref->target : nullptr;
        if (t == target)
            return n->value;
    }
    return FLT_MAX;
}
