// More menu GUI setup functions (compare fn_7100b4d0ec): each looks up a named composition
// through the GUI registry, keeps the object (dropping the temporary handle), configures it
// (including its vf_0x78) and, for the first three, hands it to the current main menu (or to
// nothing when no main menu is active). Each reports whether the composition was found.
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

static inline void CallVf78(void* composition, s32 a, bool b) {
    void** vtable = *static_cast<void***>(composition);
    reinterpret_cast<void (*)(void*, s32, bool)>(vtable[0x78 / 8])(composition, a, b);
}

// CLEANUP(steering): inlining: each function has its own inlined copy of the set-up.
template <s32 Value>
__attribute__((always_inline)) static inline bool SetUpForMenu(UnkMenuScreen* self, const char* name) {
    self->composition = fn_71011b69d8(g_unk_717271e8f8, CRntString(name)).Get();
    UnkGuiDisplayObjectContainer* const& composition = self->composition;
    // Tested as a display object: the original then reloads the slot through its address.
    UnkGuiDisplayObject* object = composition;
    if (!object)
        return false;
    fn_71011cdce8(object, 0);
    fn_71011cf2a4(composition, 0);
    fn_71011cf364(composition, Value);
    CallVf78(composition, -1500, true);
    fn_71011cde44(composition, 2);
    ReflectedObject* menu = fn_7100e033a8(g_unk_7101d47310);
    if (menu)
        menu = fn_710009d50c(menu->refl_GetDynamicClass(), fn_7100b34230()) ? menu : nullptr;
    fn_71011d968c(reinterpret_cast<UnkGuiDisplayObject*>(menu), composition);
    return true;
}

// CLEANUP(steering): inlining: each function has its own inlined copy of the set-up.
bool fn_7100b4ce74(UnkMenuScreen* self) { return SetUpForMenu<0>(self, "ChozoArchivesGalleryComposition"); }
// CLEANUP(steering): inlining: each function has its own inlined copy of the set-up.
bool fn_7100b4f2cc(UnkMenuScreen* self) { return SetUpForMenu<-1>(self, "ExtrasMenuComposition"); }
// CLEANUP(steering): inlining: each function has its own inlined copy of the set-up.
bool fn_7100b4fa9c(UnkMenuScreen* self) { return SetUpForMenu<0>(self, "GammaAdjustComposition"); }

// CLEANUP(steering): inlining: each function has its own inlined copy of the set-up.
template <s32 Value, s32 Vf78>
__attribute__((always_inline)) static inline bool SetUpOnce(UnkMenuScreen* self, const char* name) {
    if (self->composition)
        return false;
    self->composition = fn_71011b69d8(g_unk_717271e8f8, CRntString(name)).Get();
    if (!self->composition)
        return false;
    fn_71011cdce8(self->composition, 0);
    fn_71011cf2a4(self->composition, 0);
    fn_71011cf364(self->composition, Value);
    CallVf78(self->composition, Vf78, true);
    fn_71011cde44(self->composition, 2);
    return true;
}

// CLEANUP(steering): inlining: each function has its own inlined copy of the set-up.
bool fn_7100b49730(UnkMenuScreen* self) { return SetUpOnce<-1, -2000>(self, "ChozoArchivesInspectorComposition"); }
// CLEANUP(steering): inlining: each function has its own inlined copy of the set-up.
bool fn_7100b517ec(UnkMenuScreen* self) { return SetUpOnce<-1, -2000>(self, "PopUpComposition"); }
// CLEANUP(steering): inlining: each function has its own inlined copy of the set-up.
bool fn_7100b519bc(UnkMenuScreen* self) { return SetUpOnce<0, -1500>(self, "SlotOptionsComposition"); }
