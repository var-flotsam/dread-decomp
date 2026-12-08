// Unit 1223 (CDropComponent): whether the drop is allowed: off while either of two tunable flags is set,
// otherwise it needs the owner's flag, then a blackboard flag or a tunable one, then the owner's state.
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/CBlackboard.h"
#include "game/CDropComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1645.h"
#include "types.h"

using base::global::CStrId;

struct UnkDropFlags_71007c1d50 {
    u8 pad_0x0[0x29];
    bool field_0x29;
    u8 field_0x2a;
    bool field_0x2b;
    bool field_0x2c;
};

struct UnkDropState_71007c1d50 {
    u8 pad_0x0[0x70];
    s32 field_0x70;
};

struct UnkDropOwner_71007c1d50 {
    u8 pad_0x0[0x1b8];
    UnkDropState_71007c1d50* field_0x1b8;
};

struct UnkDropInfo_71007c1d50 {
    u8 pad_0x0[0x68];
    u8 field_0x68;
};

struct UnkDrop_71007c1d50 {
    u8 pad_0x0[0x30];
    UnkDropOwner_71007c1d50* field_0x30;
    u8 pad_0x38[0x170 - 0x38];
    UnkDropInfo_71007c1d50* field_0x170;
};

void* fn_71007c395c(UnkDropOwner_71007c1d50* owner);

bool fn_71007c1d50(UnkDrop_71007c1d50* self) {
    bool allowed = false;
    const UnkDropFlags_71007c1d50& tunable = reinterpret_cast<const UnkDropFlags_71007c1d50&>(g_unk_717271b668);
    if (tunable.field_0x2c | tunable.field_0x29)
        return false;
    if (self->field_0x170->field_0x68) {
        CBlackboard* blackboard = &g_unk_7101d47310->field_0x968;
        const CStrId& id = GameManagerIdTable().field_0x1150;
        CGameBBPropID& qid = ItemQualifiedId(g_unk_7172759178);
        if (qid.id.data == &g_string_pool->empty)
            fn_7100ae9a10(&qid, ItemSource(g_unk_7172759178), base::global::CStrId::Empty());
        if (CBlackboard::CSection* section = fn_7101047270(blackboard, id))
            fn_710006d11c(section, &qid.id, &allowed);
        if (!allowed)
            allowed = tunable.field_0x2b | tunable.field_0x2a;
        if (allowed) {
            UnkDropOwner_71007c1d50* owner = self->field_0x30;
            UnkDropState_71007c1d50* state = owner->field_0x1b8;
            if (!state || (allowed = state->field_0x70 == 2))
                allowed = true;
            else
                allowed = fn_71007c395c(owner) != nullptr;
        }
    }
    return allowed;
}
