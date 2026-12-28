// GUI::CProfileButton's unit (tools/tu_map.py): with the main menu up, shows the "SlotInfoComposition"
// of the button's save slot when the slot holds a game, else the "EmptyContent" container, then runs the
// base update.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CButton.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkMainMenuSlots.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkProfileButton_lb64c38 : UnkGuiDisplayObjectContainer {
    u8 pad_0x198[0x2a8 - sizeof(UnkGuiDisplayObjectContainer)];
    s32 slot;  // 0x2a8
};
static_assert(__builtin_offsetof(UnkProfileButton_lb64c38, slot) == 0x2a8, "");

// The base button's update, as src/game/GUI/CRumbleTunableButton/CRumbleTunableButton_Init_lb654d0.cpp
// declares it.
struct UnkRumbleTunableButton_ovb0085;

struct UnkSlotInfoComposition_lb64c38 : UnkGuiDisplayObject {
    u8 pad_0x198[0x230 - sizeof(UnkGuiDisplayObject)];
    s32 slot;  // 0x230
};
static_assert(__builtin_offsetof(UnkSlotInfoComposition_lb64c38, slot) == 0x230, "");

template <const base::reflection::CClass* (*Class)()>
static inline bool Is(UnkGuiDisplayObject* obj) {
    return fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(obj->GetClass()),
                         reinterpret_cast<const base::reflection::CType*>(Class()));
}

template <const base::reflection::CClass* (*Class)()>
static inline UnkGuiDisplayObject* As(UnkGuiDisplayObject* obj) {
    return obj && Is<Class>(obj) ? obj : nullptr;
}

void fn_7100b64c38(UnkProfileButton_lb64c38* self) {
    auto* menu = static_cast<UnkMainMenuMode*>(fn_7100deab70(g_unk_7101d47310, CRntString("MAINMENU")));
    if (menu) {
        fn_7100df9728(g_unk_7101d47310);
        const UnkMenuSaveSlot& slot = menu->GetSlot(self->slot);
        UnkGuiDisplayObject* empty =
            As<fn_71011d7b84>(fn_71011d94d4(self, CStrId("EmptyContent", true)));
        UnkSaveSlotEntryCopy entry(slot.entry);
        if (entry.IsUsed()) {
            if (empty)
                fn_71011cdce8(empty, false);
            UnkGuiDisplayObject* info =
                As<fn_71011d7b84>(fn_71011d94d4(self, CStrId("SlotInfoComposition", true)));
            if (info) {
                if (Is<fn_7100b79b74>(info))
                    static_cast<UnkSlotInfoComposition_lb64c38*>(info)->slot = self->slot;
                fn_71011cdce8(info, true);
            }
        } else {
            if (empty)
                fn_71011cdce8(empty, true);
            UnkGuiDisplayObject* info =
                As<fn_71011d7b84>(fn_71011d94d4(self, CStrId("SlotInfoComposition", true)));
            if (info)
                fn_71011cdce8(info, false);
        }
    }
    fn_71011bf3a0(reinterpret_cast<UnkRumbleTunableButton_ovb0085*>(self));
}
