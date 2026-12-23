// GUI::CDialogComposition's unit (tools/tu_map.py): opens a dialog page. Shows the text label with the given
// text, hides the continue arrow, sends the page's event, posts the page's sound state, stores the page
// parameters and slows the player's input for half a second. Names and layouts are placeholders.
#include "base/DeferredSet.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CInputComponent.h"
#include "game/GUI/CAmiiboComposition.h"
#include "game/GUI/CDialogComposition.h"
#include "game/GUI/CDisplayObjectContainer.h"
#include "game/GUI/CLabel.h"
#include "game/UnkDlgIdData_ovb0069.h"
#include "game/UnkDlgId_ovb0069.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2747.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

__attribute__((visibility("hidden"))) extern u8 g_unk_717275db98[];
struct UnkEnumType;
extern UnkEnumType g_unk_71729f01c8;

static inline UnkGuiObj* FindLabel(void* self, const UnkDlgId_ovb0069& id) {
    UnkGuiObj* obj;
    {
        CRntString path(id.Text());
        obj = fn_71011d9508(static_cast<UnkGuiObj*>(self), reinterpret_cast<const char* const*>(&path));
        if (obj && !fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(obj->GetClass()),
                                  reinterpret_cast<const base::reflection::CType*>(fn_71011e8dfc())))
            obj = nullptr;
    }
    return obj;
}

struct UnkDialogText;

// A callback: an object and the function called with it (an empty one is two nulls).
struct UnkDialogCallback {
    void* object;
    void (*fn)(void*);
};

struct UnkDialogOpen_lb01e60 {
    void** vtable;
    u8 pad_0x8[0x228];
    base::DeferredSet<void>* watch;  // 0x230
    u8 pad_0x238[0xb0];
    CStrId field_0x2e8;
    UnkDialogCallback field_0x2f0;
    CStrId field_0x300;
    UnkDialogCallback field_0x308;

    void SendEvent(const char* name, bool flag) {
        reinterpret_cast<void (*)(UnkDialogOpen_lb01e60*, const char*, bool)>(vtable[0x1e8 / 8])(this, name, flag);
    }
};
static_assert(__builtin_offsetof(UnkDialogOpen_lb01e60, field_0x308) == 0x308, "layout");

struct UnkInputPlayer_lb01e60 {
    u8 pad_0x0[0x1d8];
    UnkInputComponent* input;
};

bool fn_7100b01e60(void* target, const UnkDialogText* text, void* arg2, const CStrId& arg3,
                   const UnkDialogCallback* on_close, const CStrId* id, const UnkDialogCallback* on_open) {
    auto* self = static_cast<UnkDialogOpen_lb01e60*>(target);
    const CStrId& page = *static_cast<const CStrId*>(arg2);
    UnkGuiObj* label = FindLabel(self, reinterpret_cast<const UnkDlgId_ovb0069&>(g_unk_717275db70));
    base::DeferredSet<void>** slot = &self->watch;
    if (*slot) {
        fn_71004f3ea4(*slot, slot);
        *slot = nullptr;
    }
    *slot = reinterpret_cast<base::DeferredSet<void>*>(reinterpret_cast<char*>(label) + 0x198);
    fn_71004f3cf0(*slot, slot);
    fn_71011cdce8(reinterpret_cast<UnkGuiObj*>(self), true);
    fn_71011cdc30(reinterpret_cast<UnkGuiObj*>(self), true);
    fn_71011eec60(label, 4);
    fn_71011ec468(static_cast<UnkGuiLabel*>(label), *reinterpret_cast<const UnkGuiText*>(text), false);
    fn_71011ef574(reinterpret_cast<UnkLabelScroller_b0035*>(label));
    fn_71011cfba8(label, 1.0f);

    UnkGuiObj* arrow = FindLabel(self, g_unk_717275db78);
    fn_71011cdce8(arrow, false);

    self->SendEvent(reinterpret_cast<const UnkDlgId_ovb0069&>(page).Text(), false);
    bool opening = page == CStrId("OnPageOpen", true);
    fn_7100fc9d78(g_unk_717275c380,
                  opening ? reinterpret_cast<UnkStateKey*>(&g_unk_71729f01c8) : &g_unk_71729f0178, self);

    self->field_0x2f0.fn = nullptr;
    self->field_0x2f0.object = nullptr;
    self->field_0x2e8 = arg3;
    self->field_0x2f0 = *on_close;
    self->field_0x308.fn = nullptr;
    self->field_0x308.object = nullptr;
    self->field_0x300 = *id;
    self->field_0x308 = *on_open;

    auto* player = reinterpret_cast<UnkInputPlayer_lb01e60*>(fn_7100dec788(g_unk_7101d47310));
    if (player) {
        UnkInputComponent* input = player->input;
        if (input && fn_710087238c(input))
            fn_71008724b4(0.5f, input, g_unk_717275db98, false);
    }
    return true;
}
