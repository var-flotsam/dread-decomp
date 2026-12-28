// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/UnkHandleCallbackSet.h"
#include "base/UnkNamedRegistry.h"
#include "base/global/CRntString.h"
#include "game/CSpawnPointComponent.h"
#include "game/CSpawnerActorBlueprint.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU57.h"
#include "game/UnkGameManager.h"
#include "game_s2/WeakHandle.h"

struct UnkCentralUnit_b49;

struct UnkCentralUnitActor_71007754b8 {
    u8 pad_0x0[0x30];
    base::global::StringPoolEntry* field_0x30;  // 0x30
};

struct UnkCentralUnitTarget_71007754b8 {
    u8 pad_0x0[0x10];
    UnkCentralUnitActor_71007754b8* field_0x10;  // 0x10
};

struct UnkCentralUnitView_71007754b8 {
    u8 pad_0x0[0x18];
    UnkCentralUnitActor_71007754b8* field_0x18;  // 0x18
    u8 pad_0x20[0x9b8 - 0x20];
    CGameLink<CActor> field_0x9b8;  // 0x9b8
};

// The id's whole string, counting the read.
static inline const base::global::CRntString& StringOf_71007754b8(base::global::StringPoolEntry* const& id) {
    ++id->reads;
    return id->String();
}

// The target behind the actor link, resolving it first.
static inline UnkCentralUnitTarget_71007754b8* LinkTarget_71007754b8(UnkCentralUnitView_71007754b8* self) {
    CSpawnPointComponent::ResolveLink(self->field_0x9b8);
    return reinterpret_cast<UnkCentralUnitTarget_71007754b8*>(self->field_0x9b8.handle.ptr);
}

// With a linked target and fn_7100dfbe3c's yes, hands the game manager (fn_7100dfaf88) the unit's
// string with "_dead" appended and the target's string.
void fn_71007754b8(UnkCentralUnit_b49* unit) {
    auto* self = reinterpret_cast<UnkCentralUnitView_71007754b8*>(unit);
    UnkCentralUnitTarget_71007754b8* target = LinkTarget_71007754b8(self);
    if (target && target->field_0x10 && fn_7100dfbe3c(g_unk_7101d47310)) {
        base::global::CRntString tag(StringOf_71007754b8(self->field_0x18->field_0x30));
        CRntString_AppendCString(&tag, "_dead");
        fn_7100dfaf88(g_unk_7101d47310, &tag, StringOf_71007754b8(LinkTarget_71007754b8(self)->field_0x10->field_0x30), false);
    }
}
