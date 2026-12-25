// CCharClassStartForceEmmyChasePulseEvent's unit (tools/tu_map.py): the event's run: when the actor
// argument is set and the event's id (+0x10) is not empty, the central unit of the lazily created
// registry g_unk_71726bee10 (fn_7100ddb768) starts the forced chase pulse with that id
// (fn_7100775610, on).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAutsharpAIComponent.h"
#include "game/UnkChasePulseEvent_ovb0069.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU2547.h"
#include "types.h"

using base::global::CStrId;

struct UnkDoorRegistry_b61;
struct UnkUnit2547;
struct UnkCentralUnit;

void CCharClassStartForceEmmyChasePulseEvent_StartForcedChasePulseById(UnkChasePulseEvent_ovb0069* self, void** actor) {
    if (!*actor)
        return;
    if (self->id.data == &g_string_pool->empty)
        return;
    UnkDoorRegistry_b61* reg = g_unk_71726bee10;
    if (!reg) {
        reg = static_cast<UnkDoorRegistry_b61*>(AllocateObject(4, 0x3f));
        fn_7100ddb6dc(reg);
        g_unk_71726bee10 = reg;
    }
    UnkCentralUnit* unit = fn_7100ddb768(reinterpret_cast<UnkUnit2547*>(reg));
    if (!unit)
        return;
    fn_7100775610(unit, true, &self->id);
}
