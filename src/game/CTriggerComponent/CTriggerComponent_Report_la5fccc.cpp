// CTriggerComponent's unit: for the player, walks the states of its list of entries (+0x328) and passes two
// summary flags to the game manager's sub-object at +0x38: whether every state is either off or marked, and
// whether any is on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CPlayerInfo.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkRelocateActor;

struct UnkEntryState_la5fccc {
    u8 pad_0x0[0x238];
    bool field_0x238;
    u8 pad_0x239[0x5];
    u8 field_0x23e;

    bool IsOffOrMarked() const {
        if (field_0x238 && !(field_0x23e & 0x12))
            return false;
        return true;
    }
};

struct UnkEntryObj_la5fccc {
    u8 pad_0x0[0x1e8];
    UnkEntryState_la5fccc* state;  // 0x1e8
};

struct UnkEntryNode_la5fccc {
    UnkEntryObj_la5fccc* obj;
    UnkEntryNode_la5fccc* next;
};

struct UnkEntryActor_la5fccc {
    u8 pad_0x0[0x328];
    UnkEntryNode_la5fccc* entries;  // 0x328
};

void fn_7100a5fccc(UnkRelocateActor* actor) {
    if (reinterpret_cast<UnkRelocateActor*>(fn_7100dec788(g_unk_7101d47310)) != actor)
        return;
    bool any_on = false;
    bool all_quiet = true;
    UnkEntryNode_la5fccc* entries = reinterpret_cast<UnkEntryActor_la5fccc*>(actor)->entries;
    for (UnkEntryNode_la5fccc* node = entries; node; node = node->next) {
        UnkEntryState_la5fccc* state = node->obj->state;
        if (!state)
            continue;
        all_quiet = all_quiet && state->IsOffOrMarked();
        any_on = any_on || state->field_0x238;
        if (!all_quiet && any_on)
            break;
    }
    fn_7100f0e208(reinterpret_cast<char*>(g_unk_7101d47310->field_0x38), all_quiet);
    fn_7100f0e21c(reinterpret_cast<char*>(g_unk_7101d47310->field_0x38), any_on);
}
