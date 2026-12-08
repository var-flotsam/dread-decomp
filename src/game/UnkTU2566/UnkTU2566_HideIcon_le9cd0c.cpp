// Unit 2566 (CMinimapManager): when a pickable item is taken, picks the icon kind it showed on the
// minimap (missile, power bomb, generic item or life), drops that kind from the hidden-icon list and
// refreshes the minimap. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2566.h"
#include "types.h"

using base::global::CStrId;

extern CStrId g_unk_71727c8318;

inline const CStrId& StaticName_71726a47a8() {
    static CStrId s("LIFE", true);
    return s;
}

struct UnkPickable_le9cd0c {
    virtual const base::reflection::CType* GetClass() const;
    u8 pad_0x8[0x90];
    CStrId item;  // 0x98
    u8 pad_0xa0[0x8];
    f32 amount;  // 0xa8
    u8 pad_0xac[0x4];
    s32 kind;  // 0xb0
    u8 pad_0xb4[0x4];
    CStrId pickup;  // 0xb8
    u8 pad_0xc0[0x69];
    bool is_item;  // 0x129
};

struct UnkMinimapManager_le9cd0c {
    u8 pad_0x0[0xd642c8];
    base::global::CRntVector<CStrId> hidden;  // 0xd642c8
};

static inline const CStrId& ItemId(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), g_empty_str_id);
    return qid.id;
}

bool fn_7100e9cd0c(UnkMinimapManager_le9cd0c* self, UnkPickable_le9cd0c* pickable) {
    if (!pickable)
        return false;
    const base::reflection::CType* type = pickable->GetClass();
    if (!fn_710009d50c(type, fn_71009ce53c()))
        return false;

    CStrId icon;
    if (pickable->is_item) {
        if (pickable->item == ItemId(g_unk_717275a218)) {
            icon = pickable->amount > 3.0f ? g_unk_71727c8340 : g_unk_71727c8338;
        } else if (!(pickable->item == ItemId(g_unk_717275a298))) {
            icon = g_unk_71727c8318;
            fn_7100e9c43c(reinterpret_cast<UnkMapData*>(self), &pickable->item);
        }
    } else if (pickable->pickup == StaticName_71726a47a8()) {
        if (pickable->kind == 2)
            icon = g_unk_71727c8328;
        else
            icon = g_unk_71727c8330;
    }
    fn_7100e9565c(&self->hidden, &icon);
    fn_7100e957a8(reinterpret_cast<UnkMinimapOwner*>(self));
    return false;
}
