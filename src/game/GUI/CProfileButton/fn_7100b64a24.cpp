// GUI::CProfileButton's unit (tools/tu_map.py unit 1712): gaining focus. After CButton's step
// (fn_71011bf558), the "Content.Options" label of the button's container is shown when the button's
// profile slot (on the main menu) is used, hidden otherwise.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CButton.h"
#include "game/GUI/CDisplayObjectContainer.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkMainMenuSlots.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::global::CRntString;
using base::reflection::CType;

// As src/game/GUI/CButton/CButton_Focus_ovb0000.cpp and src/game/GUI/CChangeMenuStateButton/fn_7100af65b4.cpp
// declare them.
struct UnkGuiButtonFocus_ovb0000;
struct UnkObj_7100af65b4;

struct UnkProfileButton_lb64a24 {
    u8 pad_0x0[0x2a8];
    s32 slot;  // 0x2a8
};

template <const base::reflection::CClass* (*GetClass)()>
static inline UnkGuiDisplayObject* AsClass(UnkGuiDisplayObject* obj) {
    if (obj && !fn_710009d50c(reinterpret_cast<const CType*>(obj->GetClass()), reinterpret_cast<const CType*>(GetClass())))
        obj = nullptr;
    return obj;
}

void fn_7100b64a24(UnkProfileButton_lb64a24* self) {
    fn_71011bf558(reinterpret_cast<UnkGuiButtonFocus_ovb0000*>(self));
    UnkGuiDisplayObject* container =
        AsClass<fn_71011d7b84>(fn_71011c068c(reinterpret_cast<UnkObj_7100af65b4*>(self)));
    UnkGuiDisplayObject* label;
    {
        CRntString path("Content.Options");
        label = AsClass<fn_71011e8dfc>(fn_71011d9508(container, reinterpret_cast<const char* const*>(&path)));
    }
    if (!label)
        return;
    auto* menu = static_cast<UnkMainMenuMode*>(fn_7100deab70(g_unk_7101d47310, CRntString("MAINMENU")));
    if (!menu)
        return;
    UnkSaveSlotEntryCopy entry(menu->GetSlot(self->slot).entry);
    fn_71011cdce8(label, entry.IsUsed());
}
