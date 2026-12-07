// Unit 2566 (CMinimapManager::CTunableMinimapManager): refreshes whether a door Emmy FX component is
// active, reads the minimap's flag from the scenario's blackboard section and, when the hidden kinds list
// holds g_unk_71727c81b0 and the blackboard says so, adds two kinds and rebuilds. Names and layouts are
// placeholders.
#include "base/UnkAtExit.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBlackboard.h"
#include "game/CDoorEmmyFXComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkMapData.h"
#include "game/UnkSubId_7100fc4b34.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2566.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using base::reflection::ReflectedObject;

bool fn_71007b5da8(UnkDoorEmmyFX* self);
bool fn_71007b5db0(UnkDoorEmmyFX* self);

struct UnkSetFlagDef_b0200 : GameBBPropDef {
    u64 field_0x8;
    UnkQualifiedName name;
};
extern UnkSetFlagDef_b0200 g_unk_71727c9968;

// "ShowRemainingEmmis".
extern UnkPropertyEx<> g_unk_71727593b8;

struct UnkDoorEntry_le91a28 {
    u8 pad_0x0[0x10];
    ReflectedObject* component;
};

struct UnkDoorEntries_le91a28 {
    UnkDoorEntry_le91a28** data;
    u32 count;
};

struct UnkMinimapScenario_le91a28 {
    u8 pad_0x0[0x6210];
    CRntVector<CStrId> ids;
};

struct UnkMinimapTunable_le91a28 {
    u8 pad_0x0[0x68];
    UnkMinimapScenario_le91a28* scenario;
    u8 pad_0x70[0x110 - 0x70];
    CStrId field_0x110;
    u8 pad_0x118[0xd63d68 - 0x118];
    bool flag;          // 0xd63d68
    bool door_active;   // 0xd63d69
    u8 pad_0xd63d6a[0xd642c8 - 0xd63d6a];
    CRntVector<CStrId> hidden_kinds;  // 0xd642c8
};
static_assert(__builtin_offsetof(UnkMinimapTunable_le91a28, flag) == 0xd63d68, "layout");
static_assert(__builtin_offsetof(UnkMinimapTunable_le91a28, hidden_kinds) == 0xd642c8, "layout");

inline const CStrId& SectionId_le91a28() {
    static UnkGameManagerIdTable s_table asm("g_unk_7101d552d0");
    return s_table.field_0x1150;
}

static inline UnkSubId_7100fc4b34 SubId(UnkSetFlagDef_b0200& def, const CStrId& name) {
    if (!def.name.str || !def.name.str[0])
        fn_7100ae9d7c(&def.name, &def, base::global::CStrId::Empty());
    return fn_71003327a4(&def.name, &name);
}

static inline const CGameBBPropID& QualifiedId(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

void fn_7100e91a28(UnkMinimapTunable_le91a28* self, bool refresh_doors) {
    if (refresh_doors) {
        self->door_active = false;
        UnkDoorEntries_le91a28* doors = reinterpret_cast<UnkDoorEntries_le91a28*>(fn_71007b5d90());
        for (u64 i = 0; i < doors->count && !self->door_active; ++i) {
            UnkDoorEntry_le91a28* entry = doors->data[i];
            if (!entry)
                continue;
            ReflectedObject* component = entry->component;
            if (!component)
                continue;
            if (!fn_710009d50c(component->refl_GetDynamicClass(), fn_71007b55e4()))
                continue;
            UnkDoorEmmyFX* fx = reinterpret_cast<UnkDoorEmmyFX*>(component);
            self->door_active = fn_71007b5da8(fx) || fn_71007b5db0(fx);
        }
    }

    UnkGameManager* manager = g_unk_7101d47310;
    CBlackboard* blackboard = &manager->field_0x968;
    CStrId section = fn_7100dfbda4(manager, self->field_0x110);
    if (!self->flag && self->scenario && self->scenario->ids.count) {
        UnkSubId_7100fc4b34 key = SubId(g_unk_71727c9968, self->scenario->ids.data[0]);
        if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
            fn_710006d11c(s, &key.id, &self->flag);
    }

    u64 n = self->hidden_kinds.count;
    for (CStrId* it = self->hidden_kinds.data; n != 0; --n, ++it) {
        if (*it == g_unk_71727c81b0) {
            const CStrId& name = SectionId_le91a28();
            if (fn_71010474f4(blackboard, name, QualifiedId(g_unk_71727593b8).id)) {
                fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c81b0);
                fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c81b8);
                fn_7100e957a8(reinterpret_cast<UnkMinimapOwner*>(self));
            }
            break;
        }
    }
}
