// Unit 1702 (tools/tu_map.py): sets up a screen from the game manager's string at +0x7f0: copies it into the
// screen's (+0x288) and, unless the screen's mode (+0x280) is 8, remembers the parent object (+0x270), finds the list
// "Content.ListComposition" below it and sets its two flags (+0x262 unless the mode is 3, +0x263) before fn_7100b364dc.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityShinespark.h"
#include "game/GUI/CDisplayObjectContainer.h"
#include "game/GUI/CMainMenu.h"
#include "game/GUI/CPopUpComposition.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkProfileSaveArg.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU1702.h"
#include "game/UnkTU2553.h"
#include "reflected/GUI/CList.h"
#include "types.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CBlackboard.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"

using base::global::CRntString;

using UnkGuiObj = UnkGuiDisplayObject;
struct UnkMenuTarget;

struct UnkListScreen_b0249 {
    u8 pad_0x0[0x270];
    UnkGuiObj* parent;  // 0x270
    u8 pad_0x278[8];
    s32 mode;  // 0x280
    u8 pad_0x284[4];
    CRntString text;  // 0x288
};

struct UnkListOwner_b0249 {
    u8 pad_0x0[8];
    UnkGuiObj* field_0x8;
};

struct UnkListFlags_b0249 : UnkGuiObj {
};

void SetUpFileMenuListComposition(UnkListOwner_b0249* owner, UnkListScreen_b0249* screen) {
    // Lives to the end of the function, but is destroyed straight after the assignment.
    union Holder {
        CRntString str;
        Holder(const CRntString& s) : str(s) {}
        ~Holder() {}
    } copy(*reinterpret_cast<const CRntString*>(reinterpret_cast<const char*>(g_unk_7101d47310) + 0x7f0));
    CRntString_Assign(&screen->text, &copy.str);
    copy.str.~CRntString();
    if (screen->mode == 8)
        return;
    // a char store: the parent is read again afterwards
    screen->parent = owner->field_0x8;
    UnkGuiObj* root = owner->field_0x8;
    UnkGuiObj* list;
    {
        CRntString path("Content.ListComposition");
        list = fn_71011d9508(root, reinterpret_cast<const char* const*>(&path));
        if (list && !fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(list->GetClass()),
                                   reinterpret_cast<const base::reflection::CType*>(fn_71011fe904())))
            list = nullptr;
    }
    if (list) {
        GUI::CList* p = reinterpret_cast<GUI::CList*>(list);
        p->keep_selection = screen->mode != 3;
        p->finish_item_states = true;
    }
    fn_7100b364dc(reinterpret_cast<UnkMenuTarget*>(screen));
}

// Unit 1702 (tools/tu_map.py): a timer (+0x10, counting up from when it is started, -1 while stopped) that, once it
// reaches one second, stops, clears the profile's "ShowNewItemPopUp" flag, saves the profile, removes a key from the
// GUI root's list and shows the pop-up "#GUI_FILEMENU_PROMPT_NEWCHOZOMEMORIES" on the other object's pop-up
// composition (+0x540). Names and layouts are placeholders.

using base::global::CStrId;
using base::reflection::ReflectedObject;

static inline const CStrId& IdTableKey(u32 offset) {
    return *reinterpret_cast<const CStrId*>(GameManagerIdTable().pad_0x0 + offset);
}

// The property's qualified id (game/UnkGameBlackboard.h), built on first use.
static inline const CGameBBPropID& Qid(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = reinterpret_cast<CGameBBPropID&>(item.field_0x10);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, reinterpret_cast<GameBBPropDef*>(&item), base::global::CStrId::Empty());
    return qid;
}

// Stores `value` under `name` in the section `section` names (unless the blackboard is locked).
static inline void SetBool_b0249(CBlackboard* blackboard, const CStrId& section, const CGameBBPropID& name,
                                 const bool& value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<bool>();
            v.value = const_cast<bool*>(&value);
            fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(const_cast<CGameBBPropID*>(&name)), &v);
        }
    }
}

struct UnkPopUpTimer_b0249 {
    u8 pad_0x0[0x10];
    f32 timer;  // 0x10
};

struct UnkPopUpOwner_b0249 {
    u8 pad_0x0[0x540];
    ReflectedObject* popup;  // 0x540
};

void TickFileMenuNewChozoMemoriesPromptTimer(UnkPopUpTimer_b0249* self, UnkPopUpOwner_b0249* owner, f32 dt) {
    if (!(self->timer >= 0.0f))
        return;
    self->timer += dt;
    if (!(self->timer >= 1.0f))
        return;
    self->timer = -1.0f;
    UnkGameManager* gm = g_unk_7101d47310;
    CBlackboard* profile = &gm->field_0x820;
    SetBool_b0249(profile, IdTableKey(0x1be8), Qid(g_unk_717275ad68), false);
    {
        UnkProfileSaveArg arg = {nullptr, nullptr};
        fn_7100df99f8(g_unk_7101d47310, 0, &arg, 0);
    }
    fn_710002ffb4(&g_unk_717271e8f8->field_0xca8, &g_unk_7172764720);
    ReflectedObject* popup = owner->popup;
    if (popup)
        popup = fn_710009d50c(popup->refl_GetDynamicClass(), fn_7100b5e368()) ? popup : nullptr;
    CStrId id("#GUI_FILEMENU_PROMPT_NEWCHOZOMEMORIES", true);
    fn_7100b5fd6c(popup, &id.data, &base::global::CStrId::Empty(), true, false);
}
