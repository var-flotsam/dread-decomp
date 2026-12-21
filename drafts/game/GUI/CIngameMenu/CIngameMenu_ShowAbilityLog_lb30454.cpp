// CIngameMenu (unit 1681): an item was picked up or unlocked. Logs "#MLOG_ABILITY_<item name without its
// ITEM_WEAPON_ / ITEM_ prefix>" as a mission log message and, when the item is still the best of its line,
// points the Samus menu's current item at it and re-registers the menu's callback.
// Names and layouts are placeholders.
#include "base/UnkTunableLine.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/CTutoEnterLogicAction.h"
#include "game/GUI/CIngameMenu.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkMlogMessage_b42a1.h"
#include "game/UnkStrIdHandle.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CStrId;

bool fn_7100b30928(UnkIngameMenu* self, const CStrId& item);
void fn_7100b2cc40(void* self);

struct UnkSamusMenuObj_lb30454 {
    void** vtable;
    u8 unk_0x8[0x228];
    CStrId field_0x230;

    const base::reflection::CClass* Type() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkSamusMenuObj_lb30454*)>(vtable[0])(this);
    }
};

struct UnkFlagRef_lb30454 {
    u8 unk_0x0[0x10];
    u8* field_0x10;
};

struct UnkMenu_lb30454 {
    u8 unk_0x0[0x230];
    void* field_0x230;
    u8 unk_0x238[0x88];
    UnkSamusMenuObj_lb30454* field_0x2c0;
};

static inline CGameBBPropID& CamouflageId() {
    CGameBBPropID& qid = ItemQualifiedId(g_unk_717275aa58);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(g_unk_717275aa58), g_empty_str_id);
    return qid;
}

void fn_7100b30454(UnkIngameMenu* menu, const UnkStrIdHandle& handle) {
    UnkMenu_lb30454* self = reinterpret_cast<UnkMenu_lb30454*>(menu);
    const CStrId& item = handle.id;

    UnkTunableLine name;
    CRntString_AssignStrId(name.Str(), &item);

    const char* prefix = nullptr;
    ++item.data->reads;
    if (item.data != &g_string_pool->empty && CRntString_Contains(&item.data->string, "ITEM_WEAPON_")) {
        prefix = "ITEM_WEAPON_";
    } else {
        ++item.data->reads;
        if (item.data != &g_string_pool->empty && CRntString_Contains(&item.data->string, "ITEM_"))
            prefix = "ITEM_";
    }
    if (prefix) {
        CStrId prefix_id(prefix, true);
        u32 prefix_length = prefix_id.data->string.length;
        u32 rest_length = name.Length() - prefix_length;
        const char* rest_text = name.Data() + prefix_length;
        UnkTunableLine rest(rest_text, rest_length);
        name = rest;
    }

    UnkTunableLine text("#MLOG_ABILITY_");
    CRntString_Append(text.Str(), name.Str());
    UnkMlogMessage_b42a1 message(CStrId(text.CStr(), true));
    fn_7100456b7c(reinterpret_cast<u8*>(g_unk_7101d47310) + 0x2128, &message);

    if (!fn_7100b30928(menu, item))
        return;

    UnkSamusMenuObj_lb30454* samus = self->field_0x2c0;
    if (!samus) {
        fn_7100b2cc40(self);
        samus = self->field_0x2c0;
    }
    if (samus && fn_710009d50c(samus->Type(), fn_7100b65dc0()))
        samus->field_0x230 = item;

    if (item.data != CamouflageId().id.data) {
        UnkFlagRef_lb30454* ref = static_cast<UnkFlagRef_lb30454*>(g_unk_7101d47310->field_0x2258);
        u8* owner = ref ? ref->field_0x10 : nullptr;
        void** slot = &self->field_0x230;
        if (*slot) {
            fn_71004567dc(*slot, slot);
            *slot = nullptr;
        }
        *slot = owner + 0x260;
        fn_7100a58e80(owner + 0x260, slot);
    }
}
