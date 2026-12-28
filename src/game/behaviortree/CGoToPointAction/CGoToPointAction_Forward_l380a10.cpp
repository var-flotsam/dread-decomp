// behaviortree::CGoToPointAction unit: the navigation query's cell check (bound by fn_7101103080 with
// the actor's navigation component as its context), passed on to the component's own check at slot
// 0x578.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkNavComponent.h"
#include "game/UnkNavComponentVtbl.h"
#include "types.h"

bool fn_7100380a10(void* ctx, UnkNavPathCandidate* candidate, u16 cell) {
    UnkNavComponent* component = static_cast<UnkNavComponent*>(ctx);
    return component->vtable->vf_0x578(component, candidate, cell);
}
