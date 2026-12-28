// CCharClassHideCutsceneActorEvent's unit (tools/tu_map.py): hides a cutscene actor. With an
// actor name (+0x10) the request goes to the cutscene manager (fn_71011986c8 on
// g_unk_7101d47330); without one the event's own entity is hidden (fn_71002334fc) and, when the
// flag at +0x18 is set, the entries of the object at +0x50 of its component (+0x228) are reset.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkCutsceneActorComponent_ovb0062.h"
#include "game/UnkCutsceneActorEntity_ovb0062.h"
#include "game/UnkCutsceneActorEvent_ovb0062.h"
#include "game/UnkCutsceneActorState_ovb0062.h"
#include "game/UnkTU0.h"
#include "game/UnkTU253.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU341.h"
#include "types.h"

using base::global::CStrId;

struct UnkStruct_71002334fc;
struct UnkResetOwner;

void CCharClassHideCutsceneActorEvent_HideNamedActorOrOwner(UnkCutsceneActorEvent_ovb0062* self, UnkCutsceneActorEntity_ovb0062** owner) {
    if (!*owner)
        return;
    if (self->actor.data != &g_string_pool->empty) {
        fn_71011986c8(g_unk_7101d47330, &self->actor, false, self->flag);
        return;
    }
    fn_71002334fc(reinterpret_cast<UnkStruct_71002334fc*>(*owner), false);
    if (self->flag) {
        if (UnkCutsceneActorState_ovb0062* state = (*owner)->component->state)
            fn_71001c3270(state->entries);
    }
}
