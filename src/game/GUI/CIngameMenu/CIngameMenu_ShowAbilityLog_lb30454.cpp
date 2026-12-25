// CIngameMenu (unit 1681): shows the mission log line of an acquired item ("#MLOG_ABILITY_<name>") and, for
// some items, points the Samus menu at it and re-registers the menu's callback.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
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
using base::reflection::CClass;
using base::reflection::ReflectedObject;

bool fn_7100b30928(UnkNoArg, const CStrId& item);

struct UnkSamusMenu_lb30454 : ReflectedObject {
    u8 pad_0x8[0x228];
    CStrId field_0x230;
};

struct UnkFlagRef_lb30454 {
    u8 pad_0x0[0x10];
    u8* field_0x10;
};

struct UnkMenu_lb30454 {
    u8 pad_0x0[0x230];
    void* field_0x230;
    u8 pad_0x238[0x88];
    void* field_0x2c0;
};

static inline ReflectedObject* GetComposition(UnkMenu_lb30454* self) {
    if (!self->field_0x2c0)
        fn_7100b2cc40(reinterpret_cast<UnkStateOwner*>(self));
    return static_cast<ReflectedObject*>(self->field_0x2c0);
}

static inline CGameBBPropID& CamouflageId() {
    CGameBBPropID& qid = ItemQualifiedId(g_unk_717275aa58);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(g_unk_717275aa58), g_empty_str_id);
    return qid;
}

static inline bool NameContains(const CStrId& id, const char* text) {
    ++id.data->reads;
    return id.data != &g_string_pool->empty && CRntString_Contains(&id.data->string, text);
}

// CLEANUP(steering): offset-form: the manager's callback set at +0x2128 and the composition's flag at +0x260, passed at their offsets
void fn_7100b30454(UnkIngameMenu* menu, const UnkStrIdHandle& handle) {
    UnkMenu_lb30454* self = reinterpret_cast<UnkMenu_lb30454*>(menu);
    const CStrId& item = handle.id;

    UnkTunableLine name;
    CRntString_AssignStrId(name.Str(), &item);

    if (NameContains(item, "ITEM_WEAPON_")) {
        CStrId prefix_id("ITEM_WEAPON_", true);
        u32 prefix_length = prefix_id.data->string.length;
        u32 length = name.Length() - prefix_length;
        UnkTunableLine rest(name.Data() + prefix_length, length);
        name = rest;
    } else if (NameContains(item, "ITEM_")) {
        CStrId prefix_id("ITEM_", true);
        u32 prefix_length = prefix_id.data->string.length;
        u32 length = name.Length() - prefix_length;
        UnkTunableLine rest(name.Data() + prefix_length, length);
        name = rest;
    }

    UnkTunableLine text("#MLOG_ABILITY_");
    CRntString_Append(text.Str(), name.Str());
    UnkMlogMessage_b42a1 message(CStrId(text.CStr(), true));
    fn_7100456b7c(reinterpret_cast<u8*>(g_unk_7101d47310) + 0x2128, &message);

    if (!fn_7100b30928(UnkNoArg(), item))
        return;

    ReflectedObject* composition = GetComposition(self);
    if (composition && fn_710009d50c(composition->refl_GetDynamicClass(), fn_7100b65dc0()))
        static_cast<UnkSamusMenu_lb30454*>(composition)->field_0x230 = item;

    if (!(item == CamouflageId().id)) {
        void*& slot = self->field_0x230;
        UnkFlagRef_lb30454* ref = static_cast<UnkFlagRef_lb30454*>(g_unk_7101d47310->field_0x2258);
        u8* owner = ref ? ref->field_0x10 : nullptr;
        if (slot) {
            fn_71004567dc(slot, &slot);
            slot = nullptr;
        }
        slot = owner + 0x260;
        fn_7100a58e80(owner + 0x260, &slot);
    }
}
