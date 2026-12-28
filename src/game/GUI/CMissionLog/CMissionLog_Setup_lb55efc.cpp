// GUI::CMissionLog (unit 1706): the log's set-up after the base composition's. It finds the scroll bar composition
// and its two parts, keeps weak handles on the buttons and arrows it finds by name, makes the objectives list and the
// entries label when missing, and labels the close button "close" or "back".
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CDisplayObjectContainer.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU2747.h"
#include "game/UnkTunableLabelView_b0266.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

#define HIDDEN __attribute__((visibility("hidden")))
extern HIDDEN CStrId g_unk_7172765010;
extern HIDDEN CStrId g_unk_7172765018;
extern HIDDEN CStrId g_unk_7172765020;
extern HIDDEN CStrId g_unk_7172765028;
extern HIDDEN CStrId g_unk_7172765030;
extern HIDDEN CStrId g_unk_7172765038;
extern HIDDEN CStrId g_unk_7172765040;
extern HIDDEN CStrId g_unk_7172765048;

struct UnkStruct_71011ebdb4;
void fn_71011ff474(UnkGuiDisplayObject* list);
struct UnkMissionLog_lb55efc;
struct UnkMissionLog_lb56980;
void fn_7100b56980(UnkMissionLog_lb56980* self);

struct UnkEntriesLabel_lb55efc {
    u8 pad_0x0[0x321];
    bool wrap;  // 0x321
};

struct UnkMissionLog_lb55efc : UnkGuiDisplayObjectContainer {
    u8 pad_0x198[0x238 - 0x198];
    UnkGuiDisplayObject* objectives;  // 0x238
    UnkEntriesLabel_lb55efc* entries;  // 0x240
    u8 pad_0x248[0x2a4 - 0x248];
    bool field_0x2a4;
    u8 pad_0x2a5[0x2b8 - 0x2a5];
    UnkGuiDisplayObject* scroll_bar;     // 0x2b8
    UnkGuiDisplayObject* scroll_part_a;  // 0x2c0
    UnkGuiDisplayObject* scroll_part_b;  // 0x2c8
    u8 pad_0x2d0[0x2d8 - 0x2d0];
    WeakHandle* buttons[3];      // 0x2d8
    WeakHandle* close_button;    // 0x2f0
    WeakHandle* continue_down;   // 0x2f8
    WeakHandle* continue_up;     // 0x300

    UnkGuiDisplayObject* CloseButton() const {
        return close_button ? reinterpret_cast<UnkGuiDisplayObject*>(close_button->target) : nullptr;
    }
};
static_assert(__builtin_offsetof(UnkMissionLog_lb55efc, buttons) == 0x2d8, "layout");
static_assert(__builtin_offsetof(UnkMissionLog_lb55efc, continue_up) == 0x300, "layout");

// `object` when it is a GUI::CDisplayObjectContainer, else null.
static inline UnkGuiDisplayObjectContainer* AsContainer(UnkGuiDisplayObject* object) {
    return object && fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(object->GetClass()),
                                   reinterpret_cast<const base::reflection::CType*>(fn_71011d7b84()))
               ? static_cast<UnkGuiDisplayObjectContainer*>(object)
               : nullptr;
}

// `object` when it is a GUI::CDisplayObject, else null.
static inline UnkGuiDisplayObject* AsObject(UnkGuiDisplayObject* object) {
    return object && fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(object->GetClass()),
                                   reinterpret_cast<const base::reflection::CType*>(fn_71011c3868()))
               ? object
               : nullptr;
}

// The object at a dotted path below the log.
static inline UnkGuiDisplayObject* Lookup(UnkMissionLog_lb55efc* self, const CRntString& path) {
    return fn_71011d9508(self, reinterpret_cast<const char* const*>(&path));
}

// Makes `slot` refer to the weak handle of `target`, if there is one.
static inline void Keep(WeakHandle** slot, UnkGuiDisplayObject* target) {
    if (target)
        AssignRef(slot, GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(target)));
}

// Finishes a new object: names it and registers it with the root when it takes part in the updates.
template <class T>
static inline T* Register(UnkGuiRoot* root, T* made, const CStrId& name) {
    if (!made)
        return made;
    UnkGuiDisplayObject* object = reinterpret_cast<UnkGuiDisplayObject*>(made);
    object->vf_0x18();
    UnkTunableLabelView_b0266* view = reinterpret_cast<UnkTunableLabelView_b0266*>(object);
    view->name = name;
    if (!view->field_0x187 &&
        (view->field_0x188 || view->field_0x184 ||
         (fn_71011cde14(object)->field_0x3c && (fn_71011ceac0(object) || fn_71011ceb34(object)))))
        fn_71011b5598(root, object);
    return made;
}

// The new list and label of the log.
static inline UnkGuiDisplayObject* NewList() {
    UnkGuiDisplayObject* list = static_cast<UnkGuiDisplayObject*>(AllocateObject(0x268, 0xc));
    fn_71011ff474(list);
    return list;
}

static inline UnkEntriesLabel_lb55efc* NewLabel() {
    void* label = AllocateObject(0x340, 0xc);
    fn_71011ebdb4(static_cast<UnkStruct_71011ebdb4*>(label));
    return static_cast<UnkEntriesLabel_lb55efc*>(label);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100b55efc(UnkMissionLog_lb55efc* self) {
    fn_71011d9b3c(reinterpret_cast<UnkPanel_71011dfeb0*>(self));
    self->field_0x2a4 = false;
    if (!self->scroll_bar) {
        self->scroll_bar = AsContainer(Lookup(self, CRntString("Content.ScrollBarComposition")));
        self->scroll_part_b = fn_71011d94d4(AsContainer(self->scroll_bar), g_unk_7172765010);
        self->scroll_part_a = fn_71011d94d4(AsContainer(self->scroll_bar), g_unk_7172765018);
    }
    Keep(&self->buttons[0], fn_71011d94d4(self, g_unk_7172765020));
    Keep(&self->buttons[1], fn_71011d94d4(self, g_unk_7172765028));
    Keep(&self->buttons[2], fn_71011d94d4(self, g_unk_7172765030));
    Keep(&self->close_button, fn_71011d94d4(self, g_unk_7172765038));
    UnkGuiDisplayObject* down = AsObject(Lookup(self, CRntString("Content.ContinueDown")));
    Keep(&self->continue_down, down);
    UnkGuiDisplayObject* up = AsObject(Lookup(self, CRntString("Content.ContinueUp")));
    Keep(&self->continue_up, up);

    if (!self->objectives || !self->entries) {
        UnkGuiDisplayObject* content = AsContainer(Lookup(self, CRntString("Content.ListComposition")));
        self->objectives = Register(g_unk_717271e8f8, NewList(), g_unk_7172765040);
        fn_71011d968c(content, self->objectives);
        self->entries = Register(g_unk_717271e8f8, NewLabel(), g_unk_7172765048);
        self->entries->wrap = true;
        fn_71011d968c(content, reinterpret_cast<UnkGuiDisplayObject*>(self->entries));
    }

    if (fn_7100deabc4(g_unk_7101d47310))
        fn_71011ec424(self->CloseButton(), CRntString("#GUI_MAPMENU_LABEL_CLOSE"));
    else if (fn_7100deac24(g_unk_7101d47310))
        fn_71011ec424(self->CloseButton(), CRntString("#GUI_MAPMENU_LABEL_BACK"));
    fn_7100b56980(reinterpret_cast<UnkMissionLog_lb56980*>(self));
}
