// CTriggerComponent's unit (tools/tu_map.py unit 1578): drops an actor from the trigger, if it has a record
// there. The record is removed, the actor's list of triggers and, for the player, the game manager are
// updated.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CPlayerInfo.h"
#include "game/CTriggerComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTriggerComponent_la5f960.h"
#include "types.h"

#include <algorithm>

static inline bool IsPlayer(const UnkTriggerActor_la5f960* actor) {
    return fn_7100dec788(g_unk_7101d47310) == reinterpret_cast<const UnkPlayer*>(actor);
}

// Whether the player is still allowed after one more trigger: an active one must have a flag of 0x12.
static inline bool StaysAllowed(bool allowed, const UnkTriggerBytes_7100a5f960* state) {
    if (!allowed || (state->field_0x238 && !(state->field_0x23e & 0x12)))
        return false;
    return true;
}

// The game manager's part at +0x38 that the player's trigger state goes to.
static inline char* TriggerState() {
    return reinterpret_cast<char*>(g_unk_7101d47310->field_0x38);
}

void fn_7100a5f960(UnkTriggerComponent_la5f960* self, UnkTriggerActor_la5f960* actor) {
    UnkTriggerRef_7100a5f960* it = std::find_if(self->refs.begin(), self->refs.end(),
                                                [actor](const UnkTriggerRef_7100a5f960& record) {
                                                    return record.handle && record.Actor() == actor;
                                                });
    if (it == self->refs.end())
        return;

    if (fn_7100df5c38(g_unk_7101d47310, actor))
        self->field_0x1e8 = g_empty_str_id;

    self->refs.Erase(it);
    self->vf_0x188(actor, nullptr);

    UnkTriggerNode_7100a5f960* node = actor->triggers.head;
    while (node && node->actor != self->owner)
        node = node->next;
    if (node)
        actor->triggers.Remove(node);

    if (IsPlayer(actor)) {
        bool allowed = true;
        bool active = false;
        for (UnkTriggerNode_7100a5f960* n = actor->triggers.head; n; n = n->next) {
            UnkTriggerBytes_7100a5f960* state = n->actor->field_0x1e8;
            if (state) {
                allowed = StaysAllowed(allowed, state);
                active = active || state->field_0x238;
                // Once it is not allowed and one is active, no other trigger changes the result.
                bool can_change = allowed || !active;
                if (!can_change)
                    break;
            }
        }
        fn_7100f0e208(TriggerState(), allowed);
        fn_7100f0e21c(TriggerState(), active);
    }

    if (self->refs.count == 0)
        self->vf_0x1a0(actor, nullptr);
}
