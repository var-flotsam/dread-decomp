// Five main-menu GUI setup functions: each looks up a named composition through the GUI
// registry, keeps the object (dropping the temporary handle), configures it and hands it to
// the current main menu (or to nothing when no main menu is active). Each returns whether the
// composition was found.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiHandle.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkMenuScreen.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2747.h"
#include "types.h"

using base::global::CRntString;
using base::reflection::CClass;
using base::reflection::CType;
using base::reflection::ReflectedObject;

template <s32 Value>
__attribute__((always_inline)) static inline bool SetUp(UnkMenuScreen* self, const char* name) {
    self->composition = fn_71011b69d8(g_unk_717271e8f8, CRntString(name)).Get();
    UnkGuiDisplayObject* composition = self->composition;
    if (!composition)
        return false;
    fn_71011cdce8(composition, 0);
    fn_71011cf2a4(self->composition, 0);
    fn_71011cf364(self->composition, Value);
    fn_71011cde44(self->composition, 2);
    ReflectedObject* menu = fn_7100e033a8(g_unk_7101d47310);
    if (menu)
        menu = fn_710009d50c(menu->refl_GetDynamicClass(), fn_7100b34230()) ? menu : nullptr;
    fn_71011d968c(reinterpret_cast<UnkGuiDisplayObject*>(menu), self->composition);
    return true;
}

bool fn_7100b4d0ec(UnkMenuScreen* self) { return SetUp<-1>(self, "CompanyNameComposition"); }
bool fn_7100b51320(UnkMenuScreen* self) { return SetUp<-1>(self, "MissionMenuComposition"); }
bool fn_7100b51c1c(UnkMenuScreen* self) { return SetUp<0>(self, "SlotSelectionComposition"); }
bool fn_7100b52550(UnkMenuScreen* self) { return SetUp<-1>(self, "GameTitleComposition"); }
bool fn_7100b5462c(UnkMenuScreen* self) { return SetUp<-1>(self, "WarningComposition"); }
