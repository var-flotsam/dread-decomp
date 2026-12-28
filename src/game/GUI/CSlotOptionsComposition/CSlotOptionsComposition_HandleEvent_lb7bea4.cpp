// GUI::CSlotOptionsComposition: its event handler. After the container's own, an event of kind 2 titles
// the options with the selected file, labels the two copy buttons with the other two slots (empty or in use)
// and the delete button.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CButton.h"
#include "game/GUI/CDisplayObjectContainer.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiEvent_b49.h"
#include "game/UnkMainMenuSlots.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkSlotOptions_lb7bea4 : UnkGuiDisplayObject {
    u8 pad_0x198[0x98];
    s32 slot;  // 0x230
};
static_assert(__builtin_offsetof(UnkSlotOptions_lb7bea4, slot) == 0x230, "layout");

// A copy or delete button: the slot it acts on and the one it copies to.
struct UnkSlotButton_lb7bea4 : UnkGuiDisplayObject {
    u8 pad_0x198[0x128];
    s32 source;  // 0x2c0
    s32 target;  // 0x2c4

    void SetSlots(s32 from, s32 to) {
        target = to;
        source = from;
    }
};
static_assert(__builtin_offsetof(UnkSlotButton_lb7bea4, target) == 0x2c4, "layout");

struct UnkMissionLogButton_ovb0079;

// The object when it is of the class `Type` returns (or derives from it), else null.
template <const base::reflection::CClass* (*Type)()>
static inline UnkGuiDisplayObject* As(UnkGuiDisplayObject* o) {
    return o && fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(o->GetClass()),
                              reinterpret_cast<const base::reflection::CType*>(Type()))
               ? o
               : nullptr;
}

static inline bool IsSlotUsed(UnkMainMenuMode* menu, s8 slot) {
    UnkSaveSlotEntryCopy entry(menu->GetSlot(slot).entry);
    return entry.IsUsed();
}

// The part of a copy button's label that says whether the slot is empty or in use.
static inline const char* SlotStateText(s8 slot) {
    const char* state = "EMPTY_";
    if (auto* menu = static_cast<UnkMainMenuMode*>(fn_7100deab70(g_unk_7101d47310, CRntString("MAINMENU")))) {
        if (IsSlotUsed(menu, slot))
            state = "INUSE_";
    }
    return state;
}

void fn_7100b7bea4(UnkSlotOptions_lb7bea4* self, UnkGuiEvent_b49* event) {
    fn_71011d99e4(self, event);
    if (event->kind != 2)
        return;
    UnkGuiDisplayObject* content = As<fn_71011d7b84>(fn_71011d94d4(reinterpret_cast<UnkGuiDisplayObjectContainer*>(self), CStrId("Content", true)));
    if (!content)
        return;
    if (UnkGuiDisplayObject* title = As<fn_71011e8dfc>(fn_71011d94d4(reinterpret_cast<UnkGuiDisplayObjectContainer*>(content), CStrId("FileSelect", true)))) {
        CRntString text("#GUI_FILESELECT_OPTIONS_TITLE_FILE_");
        fn_710007f634(&text, self->slot + 1);
        fn_71011ec424(title, text);
    }
    CStrId first("FirstSlotButton", true);
    CStrId second("SecondSlotButton", true);
    if (self->slot == 1) {
        first.ReleaseAndTake(CStrId("SecondSlotButton", true));
        second.ReleaseAndTake(CStrId("FirstSlotButton", true));
    }
    UnkGuiDisplayObject* list = As<fn_71011fe904>(fn_71011d94d4(reinterpret_cast<UnkGuiDisplayObjectContainer*>(content), CStrId("ListComposition", true)));
    if (!list)
        return;
    // The two copy buttons, labelled with the slots one and two after the selected one.
    if (UnkGuiDisplayObject* object = As<fn_7100afadc8>(fn_71011d94d4(reinterpret_cast<UnkGuiDisplayObjectContainer*>(list), first))) {
        UnkSlotButton_lb7bea4* button = static_cast<UnkSlotButton_lb7bea4*>(object);
        s32 slot = (self->slot + 1) % 3;
        CRntString text("#GUI_FILESELECT_OPTIONS_LABEL_COPY_");
        CRntString_AppendCString(&text, SlotStateText(slot));
        fn_710007f634(&text, slot + 1);
        button->SetSlots(self->slot, slot);
        fn_71011ec424(fn_71011c08dc(reinterpret_cast<UnkMissionLogButton_ovb0079*>(button)), text);
    }
    if (UnkGuiDisplayObject* object = As<fn_7100afadc8>(fn_71011d94d4(reinterpret_cast<UnkGuiDisplayObjectContainer*>(list), second))) {
        UnkSlotButton_lb7bea4* button = static_cast<UnkSlotButton_lb7bea4*>(object);
        s32 slot = (self->slot + 2) % 3;
        CRntString text("#GUI_FILESELECT_OPTIONS_LABEL_COPY_");
        CRntString_AppendCString(&text, SlotStateText(slot));
        fn_710007f634(&text, slot + 1);
        button->SetSlots(self->slot, slot);
        fn_71011ec424(fn_71011c08dc(reinterpret_cast<UnkMissionLogButton_ovb0079*>(button)), text);
    }
    if (UnkGuiDisplayObject* object = As<fn_7100b00714>(fn_71011d94d4(reinterpret_cast<UnkGuiDisplayObjectContainer*>(list), CStrId("DeleteSlotButton", true)))) {
        UnkSlotButton_lb7bea4* button = static_cast<UnkSlotButton_lb7bea4*>(object);
        button->source = self->slot;
        UnkGuiDisplayObject* label = fn_71011c08dc(reinterpret_cast<UnkMissionLogButton_ovb0079*>(button));
        fn_71011ec424(label, CRntString("#GUI_FILESELECT_OPTIONS_LABEL_DELETE"));
    }
}
