// Unit 2566 (CMinimapManager::CTunableMinimapManager): refreshes the minimap from the current scenario's blackboard
// section: reads two flags, restyles the text block, then either keeps the position or looks it up and clamps
// it to the bounds. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "game/CBlackboard.h"
#include "game/CMapAcquisitionComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkSubId_7100fc4b34.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2567.h"
#include "game/behaviortree/CBehavior.h"
#include "types.h"

using base::global::CStrId;

struct UnkMinimapOwner_le99a64;
void fn_7100e99a64(UnkMinimapOwner_le99a64* self);
void fn_7100e94a6c(UnkMinimapOwner* self);
struct UnkMinimapTunable_b43a3;
void CMinimapManager_ReadFlagFromBlackboard(UnkMinimapTunable_b43a3* self);
void fn_7100e906bc(UnkMmOwner_b0199* self);

struct UnkSetFlagDef_b0200 : GameBBPropDef {
    u64 field_0x8;
    UnkQualifiedName name;
};
extern UnkSetFlagDef_b0200 g_unk_71727c9968;

struct UnkNamedId_b0200 : GameBBPropDef {
    u64 field_0x8;
    CGameBBPropID qid;
};
extern UnkNamedId_b0200 g_unk_71727ca210;

static inline UnkSubId_7100fc4b34 SubId(UnkSetFlagDef_b0200& def, const CStrId& name) {
    if (!def.name.str || !def.name.str[0])
        fn_7100ae9d7c(&def.name, &def, base::global::CStrId::Empty());
    return fn_71003327a4(&def.name, &name);
}

// The object's list of ids (+0x6210, its count after it).
struct UnkIdList_le993a0 {
    u8 pad_0x0[0x6210];
    const CStrId* items;
    u32 count;
};

// The part of the manager that holds the map's bounds, flags and position (+0xd63d40).
struct UnkMinimapState_le993a0 {
    f32 min_x;
    f32 min_y;
    f32 max_x;
    f32 max_y;
    u8 pad_0x10[0x18];
    bool flag_0x28;
    u8 pad_0x29[2];
    bool flag_0x2b;
    u8 pad_0x2c[0xc];
    base::math::CVector3D position;  // 0x38
};

struct UnkMinimap_le993a0 {
    u8 pad_0x0[0x68];
    UnkIdList_le993a0* ids;
    u8 pad_0x70[0x110 - 0x70];
    CStrId name;
    u8 pad_0x118[0xd63d40 - 0x118];
    UnkMinimapState_le993a0 state;  // 0xd63d40
    u8 pad_0xd63d84[0xd64548 - 0xd63d84];
    u8 block[1];
};
static_assert(__builtin_offsetof(UnkMinimap_le993a0, state) == 0xd63d40, "layout");
static_assert(__builtin_offsetof(UnkMinimap_le993a0, block) == 0xd64548, "layout");

void fn_7100e993a0(UnkMinimap_le993a0* self) {
    UnkMinimapState_le993a0& state = self->state;
    CBlackboard* blackboard = &g_unk_7101d47310->field_0x968;
    CStrId section_id = fn_7100dfbda4(g_unk_7101d47310, self->name);
    CBlackboard::CSection* section = fn_7101047414(blackboard, section_id);

    self->state.flag_0x28 = false;
    if (section && self->ids && self->ids->count) {
        UnkSubId_7100fc4b34 key = SubId(g_unk_71727c9968, *self->ids->items);
        fn_710006d11c(section, &key.id, &self->state.flag_0x28);
    }
    CMinimapManager_ReadFlagFromBlackboard(reinterpret_cast<UnkMinimapTunable_b43a3*>(self));

    u8& flag = reinterpret_cast<u8&>(state.flag_0x2b);
    flag = false;
    if (section) {
        CGameBBPropID& qid = ItemQualifiedId(g_unk_7172750dd0);
        if (qid.id.data == &g_string_pool->empty)
            fn_7100ae9a10(&qid, ItemSource(g_unk_7172750dd0), base::global::CStrId::Empty());
        fn_710006d11c(section, &qid.id, &state.flag_0x2b);
    }
    fn_7100eb7358(self->block, flag != 0, 1);

    const CStrId* current = fn_7100de9bf8(g_unk_7101d47310);
    if (self->name.data != current->data) {
        base::math::CVector3D& position = state.position;
        position.x = g_unk_710164779c.x;
        position.y = g_unk_710164779c.y;
        position.z = g_unk_710164779c.z;
        if (section) {
            if (g_unk_71727ca210.qid.id.data == &g_string_pool->empty)
                fn_7100ae9a10(&g_unk_71727ca210.qid, &g_unk_71727ca210, base::global::CStrId::Empty());
            fn_7100395d3c(section, &g_unk_71727ca210.qid.id, &position);
        }
        fn_7100e94a6c(reinterpret_cast<UnkMinimapOwner*>(self));

        base::math::CVector2D screen;
        fn_710007b430(&screen, &position);
        const f32 x = screen.x;
        const f32 kept_x = x <= state.min_x ? state.min_x : (x >= state.max_x ? state.max_x : x);
        const f32 y = screen.y;
        const f32 kept_y = y <= state.min_y ? state.min_y : (y >= state.max_y ? state.max_y : y);
        position.x = kept_x;
        position.y = kept_y;
        position.z = 0.0f;
    } else {
        fn_7100e906bc(reinterpret_cast<UnkMmOwner_b0199*>(self));
    }
    fn_7100e99a64(reinterpret_cast<UnkMinimapOwner_le99a64*>(self));
}
