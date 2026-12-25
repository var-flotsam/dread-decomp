// behaviortree::CGoToPointAction unit: the side filter of a navigation query (UnkNavSideFilter, bound
// by fn_7101103080 with the actor's navigation component as its context), passed on to the
// component's own filter at slot 0x568.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkNavComponent.h"
#include "game/UnkNavComponentVtbl.h"
#include "types.h"

bool fn_71003809ec(void* ctx, u16 cell, u8 side, void* a3, void* a4, u64 a5, u32 a6, u32 a7) {
    UnkNavComponent* component = static_cast<UnkNavComponent*>(ctx);
    return component->vtable->vf_0x568(component, cell, side, a3, a4, a5, a6, a7);
}
