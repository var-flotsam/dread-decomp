// Unit 2566 (CMinimapManager::CTunableMinimapManager): refreshes the minimap from the current scenario's blackboard
// section: reads two flags, restyles the text block, then either keeps the position or looks it up and clamps
// it to the bounds.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "game/CBlackboard.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/CMapAcquisitionComponent.h"
#include "game/UnkSubId_7100fc4b34.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2567.h"
#include "game/behaviortree/CBehavior.h"
#include "types.h"

using base::global::CStrId;

struct UnkMinimapOwner_le99a64;
void fn_7100e99a64(UnkMinimapOwner_le99a64* self);
struct UnkMinimapOwner;
void fn_7100e94a6c(UnkMinimapOwner* self);
void CMinimapManager_ReadFlagFromBlackboard(void* self);
void fn_7100e906bc(UnkMmOwner_b0199* self);

struct UnkFlagDef_le993a0 : GameBBPropDef {
    u64 field_0x8;
    UnkQualifiedName name;
};
extern UnkFlagDef_le993a0 g_unk_71727c9968;

struct UnkNamedId_le993a0 : GameBBPropDef {
    u64 field_0x8;
    CGameBBPropID qid;
};
extern UnkNamedId_le993a0 g_unk_71727ca210;

static inline UnkSubId_7100fc4b34 SubId(UnkFlagDef_le993a0& def, const CStrId* name) {
    if (!def.name.str || !def.name.str[0])
        fn_7100ae9d7c(&def.name, &def, base::global::CStrId::Empty());
    return fn_71003327a4(&def.name, name);
}

// The object's list of ids (+0x6210, its count after it).
struct UnkIdList_le993a0 {
    u8 pad_0x0[0x6210];
    const CStrId* items;
    u32 count;
};

struct UnkMinimap_le993a0 {
    u8 pad_0x0[0x68];
    UnkIdList_le993a0* ids;
    u8 pad_0x70[0x110 - 0x70];
    CStrId name;
    u8 pad_0x118[0xd63d40 - 0x118];
    f32 bounds[4];  // 0xd63d40: minimum x, y, maximum x, y
    u8 pad_0xd63d50[0x18];
    bool flag_0x28;
    u8 pad_0x29;
    bool flag_0x2a;
    u8 flag_0x2b;
    u8 pad_0x2c[0xc];
    base::math::CVector3D position;  // 0xd63d78
    u8 pad_0xd63d84[0xd64548 - 0xd63d84];
    u8 block[1];
};
static_assert(__builtin_offsetof(UnkMinimap_le993a0, flag_0x28) == 0xd63d68, "layout");
static_assert(__builtin_offsetof(UnkMinimap_le993a0, position) == 0xd63d78, "layout");

static inline f32 Clamp(const f32& v, const f32& lo, const f32& hi) {
    if (v <= lo)
        return lo;
    return v >= hi ? hi : v;
}

void fn_7100e993a0(UnkMinimap_le993a0* self) {
    CBlackboard* blackboard = &g_unk_7101d47310->field_0x968;
    CStrId section_id = fn_7100dfbda4(g_unk_7101d47310, self->name);
    CBlackboard::CSection* section = fn_7101047414(blackboard, section_id);
    self->flag_0x28 = false;
    bool show;
    if (section) {
        if (self->ids && self->ids->count) {
            UnkSubId_7100fc4b34 key = SubId(g_unk_71727c9968, self->ids->items);
            fn_710006d11c(section, &key.id, &self->flag_0x28);
        }
        CMinimapManager_ReadFlagFromBlackboard(self);
        self->flag_0x2b = false;
        CGameBBPropID& qid = ItemQualifiedId(g_unk_7172750dd0);
        if (qid.id.data == &g_string_pool->empty)
            fn_7100ae9a10(&qid, ItemSource(g_unk_7172750dd0), base::global::CStrId::Empty());
        fn_710006d11c(section, &qid.id, reinterpret_cast<bool*>(&self->flag_0x2b));
        show = self->flag_0x2b != 0;
    } else {
        CMinimapManager_ReadFlagFromBlackboard(self);
        show = false;
        self->flag_0x2b = false;
    }
    fn_7100eb7358(self->block, show, 1);
    const CStrId* current = fn_7100de9bf8(g_unk_7101d47310);
    if (self->name.data != current->data) {
        self->position.x = g_unk_710164779c.x;
        self->position.y = g_unk_710164779c.y;
        self->position.z = g_unk_710164779c.z;
        if (section) {
            if (g_unk_71727ca210.qid.id.data == &g_string_pool->empty)
                fn_7100ae9a10(&g_unk_71727ca210.qid, &g_unk_71727ca210, base::global::CStrId::Empty());
            fn_7100395d3c(section, &g_unk_71727ca210.qid.id, &self->position);
        }
        fn_7100e94a6c(reinterpret_cast<UnkMinimapOwner*>(self));
        base::math::CVector2D screen;
        fn_710007b430(&screen, &self->position);
        f32 x = Clamp(screen.x, self->bounds[0], self->bounds[2]);
        f32 y = Clamp(screen.y, self->bounds[1], self->bounds[3]);
        self->position.x = x;
        self->position.y = y;
        self->position.z = 0.0f;
    } else {
        fn_7100e906bc(reinterpret_cast<UnkMmOwner_b0199*>(self));
    }
    fn_7100e99a64(reinterpret_cast<UnkMinimapOwner_le99a64*>(self));
}
