// Unit 1223 (CDropComponent): whether the drop is allowed: never while either of two tunable flags is set,
// otherwise it needs the source's flag, then a blackboard flag or a tunable one, then the owner's state.
// Names and layouts are placeholders, except the tunable's.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/CDropComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1645.h"
#include "types.h"

using base::global::CStrId;

struct UnkDropSpawnComp_ovb0096;

struct UnkDropState_71007c1d50 {
    u8 pad_0x0[0x70];
    s32 field_0x70;
};

struct UnkDropOwner_71007c1d50 {
    u8 pad_0x0[0x1b8];
    UnkDropState_71007c1d50* field_0x1b8;
};

struct UnkDropSource_71007c1d50 {
    u8 pad_0x0[0x68];
    u8 field_0x68;
};

struct UnkDrop_71007c1d50 {
    u8 pad_0x0[0x30];
    UnkDropOwner_71007c1d50* owner;  // 0x30
    u8 pad_0x38[0x170 - 0x38];
    UnkDropSource_71007c1d50* source;  // 0x170
};

void* fn_71007c395c(UnkDropOwner_71007c1d50* owner);

// The item's qualified id, built on first use.
static inline const CGameBBPropID& Qid(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), CStrId::Empty());
    return qid;
}

static inline void GetBool(CBlackboard* set, const CStrId& section, const CGameBBPropID& name, bool* out) {
    if (CBlackboard::CSection* s = fn_7101047270(set, section))
        fn_710006d11c(s, &name.id, out);
}

bool fn_71007c1d50(UnkDropSpawnComp_ovb0096* component) {
    UnkDrop_71007c1d50* self = reinterpret_cast<UnkDrop_71007c1d50*>(component);
    bool allowed = false;
    if (g_tunable_drop_component.bIgnoreXParasiteDrop || g_tunable_drop_component.bForceNoDrop)
        return false;
    if (self->source->field_0x68) {
        GetBool(&g_unk_7101d47310->field_0x968, GameManagerIdTable().field_0x1150, Qid(g_unk_7172759178), &allowed);
        if (!allowed)
            allowed = g_tunable_drop_component.bForceXParasiteDrop || g_tunable_drop_component.bForceXParasiteSelfSpawnLoop;
        if (allowed) {
            UnkDropOwner_71007c1d50* owner = self->owner;
            UnkDropState_71007c1d50* state = owner->field_0x1b8;
            if (!state || (allowed = state->field_0x70 == 2))
                allowed = true;
            else
                allowed = fn_71007c395c(owner) != nullptr;
        }
    }
    return allowed;
}
