// CCharClassGoliathAIComponent's unit (tools/tu_map.py unit 843): fn_7100590414 gives 4, unless the actor's AI
// component is a CGoliathAIComponent whose vf_0x868 rejects the info's +0x60: then 5.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "game/UnkGoliathAI_7100590414.h"
#include "types.h"

struct UnkGoliathInfo_l590414 {
    u8 pad_0x0[0x60];
    void* field_0x60;
};

// The actor's AI component when it is a CGoliathAIComponent, otherwise null.
static inline UnkGoliathAI_7100590414* GoliathAI(UnkActor* actor) {
    UnkGoliathAI_7100590414* ai = static_cast<UnkGoliathAI_7100590414*>(actor->field_0x240);
    if (ai && fn_710009d50c(ai->vf_0x0(), fn_71005908ac()))
        return ai;
    return nullptr;
}

u32 fn_7100590414(void* self, UnkActor* actor, void* arg, UnkGoliathInfo_l590414* info) {
    UnkGoliathAI_7100590414* ai = GoliathAI(actor);
    u32 result = 4;
    if (ai && !ai->vf_0x868(info->field_0x60))
        result = 5;
    return result;
}
