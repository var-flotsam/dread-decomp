// Moves a callback (at 0x2a8) to the pop-up composition of the current main menu (its set at
// 0x260), when there is a main menu and its pop-up (at 0x540) is a GUI::CPopUpComposition.
// Three identical copies.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/CTutoEnterLogicAction.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::reflection::CClass;
using base::reflection::CType;
using base::reflection::ReflectedObject;

struct UnkCallbackSlot_afb5f8 {
    void* set;

    // Moves the callback to the set at `Offset` in `owner`.
    template <u32 Offset>
    void Watch(void* owner) {
        void** slot = &set;
        void* next = static_cast<char*>(owner) + Offset;
        if (*slot) {
            fn_71004567dc(*slot, slot);
            *slot = nullptr;
        }
        *slot = next;
        fn_7100a58e80(next, slot);
    }
};

struct UnkMainMenu_afb5f8 {
    u8 unk_0x0[0x540];
    ReflectedObject* popup;
};

struct UnkPopUpListener {
    u8 unk_0x0[0x2a8];
    UnkCallbackSlot_afb5f8 callback;
};

__attribute__((always_inline)) static inline void WatchPopUp(UnkPopUpListener* self) {
    ReflectedObject* menu = fn_7100e033a8(g_unk_7101d47310);
    if (!menu || !fn_710009d50c(menu->refl_GetDynamicClass(), fn_7100b34230()))
        return;
    ReflectedObject* popup = reinterpret_cast<UnkMainMenu_afb5f8*>(menu)->popup;
    if (!popup || !fn_710009d50c(popup->refl_GetDynamicClass(), fn_7100b5e368()))
        return;
    self->callback.Watch<0x260>(popup);
}

void fn_7100afb5f8(UnkPopUpListener* self) { WatchPopUp(self); }
void fn_7100b00e18(UnkPopUpListener* self) { WatchPopUp(self); }
void fn_7100b5dd28(UnkPopUpListener* self) { WatchPopUp(self); }
