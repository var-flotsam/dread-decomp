// GUI::CMapMenuController's unit (1689): puts the map menu's widgets in the state of the entry it enters (the area
// map, the global map, a dialog over the map or the way between two modes): the button labels, and each widget
// shown or hidden, at once or faded.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "base/global/CStrId.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiHandle.h"
#include "game/UnkTU1689.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2747.h"
#include "types.h"

using base::global::CStrId;

struct UnkMapMenuController_lb41e84;
struct UnkMapMenuTeleport_lb44344;

const unk_gui::UnkColor* fn_71011ce4b4(UnkGuiDisplayObject* self);  // The display object's colour.
bool fn_7100b41e84(UnkMapMenuController_lb41e84* self);
void UpdateMapMenuTeleportButtonLabels(UnkMapMenuTeleport_lb44344* self);
bool fn_7100b37a80(const CStrId* id);
void* fn_7100afd628(UnkGuiDisplayObject*);

// The button labels' texts.
extern CStrId g_unk_7172763db0 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172763db8 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172763dc0 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172763dc8[2] __attribute__((visibility("hidden")));  // with a marker under the cursor, without
extern CStrId g_unk_7172763dd8 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172763de0[2] __attribute__((visibility("hidden")));

struct UnkRgba_lb3e5ac {
    f32 r, g, b, a;
};

enum UnkMapMenuEntryId_lb3e5ac { kAreaMap = 1, kGlobalMap = 2, kDialog = 3, kModeChange = 4, kNoEntry = 0x7fffffff };

struct UnkMapMenuStates_lb3e5ac : base::UnkUpdatedStateMachine<base::UnkUpdatedState, 4, kNoEntry> {
    // The state asked for, or else the current one.
    u32 Target() const {
        if (pending != kNoEntry)
            return pending;
        return current ? current->id : kNoEntry;
    }
};

static inline UnkGuiDisplayObject* TargetOf(UnkGuiHandleObj* handle) {
    return handle ? handle->target : nullptr;
}

static inline void PlayAnimation(UnkGuiDisplayObject* object, const char* name) {
    reinterpret_cast<void (**)(UnkGuiDisplayObject*, const char*, bool)>(*reinterpret_cast<void***>(object))[0x1e8 / 8](
        object, name, false);
}

// The label's text setter is given the label's string id.
static inline void SetLabel(UnkGuiDisplayObject* object, const CStrId* text) {
    fn_71011ecfbc(static_cast<UnkGuiLabel*>(object), reinterpret_cast<const char32_t*>(text));
}

struct UnkMapMenu_lb3e5ac : UnkGuiDisplayObject {
    u8 pad_0x198[0x230 - 0x198];
    bool focus_hidden;  // 0x230: the widget at +0x390 is hidden
    u8 pad_0x231[3];
    u32 view;  // 0x234
    u8 pad_0x238[0x240 - 0x238];
    UnkGuiHandleObj* handle_0x240;
    u8 pad_0x248[0x250 - 0x248];
    UnkGuiHandleObj* handle_0x250;
    u8 pad_0x258[0x261 - 0x258];
    bool field_0x261;
    u8 pad_0x262[6];
    UnkGuiHandleObj* handle_0x268;
    u8 pad_0x270[0x2f8 - 0x270];
    UnkGuiHandleObj* handle_0x2f8;
    UnkGuiHandleObj* handle_0x300;
    UnkGuiHandleObj* handle_0x308;
    UnkGuiHandleObj* handle_0x310;
    UnkGuiHandleObj* handle_0x318;
    UnkGuiHandleObj* handle_0x320;
    UnkGuiHandleObj* handle_0x328;
    UnkGuiHandleObj* handle_0x330;
    UnkGuiHandleObj* handle_0x338;  // the accept button
    UnkGuiHandleObj* handle_0x340;  // the cancel button
    UnkGuiHandleObj* handle_0x348;
    u8 pad_0x350[0x370 - 0x350];
    UnkGuiHandleObj* handle_0x370;
    u8 pad_0x378[0x388 - 0x378];
    UnkGuiHandleObj* handle_0x388;
    UnkGuiHandleObj* handle_0x390;
    u8 pad_0x398[0x6f0 - 0x398];
    s32 next_mode;  // 0x6f0
    u8 pad_0x6f4[0x8c0 - 0x6f4];
    s32 field_0x8c0;
    u8 pad_0x8c4[0x8e8 - 0x8c4];
    bool field_0x8e8;
    bool teleporting;  // 0x8e9
    u8 pad_0x8ea[0x918 - 0x8ea];
    UnkMapMenuStates_lb3e5ac states;  // 0x918

    // Shows or hides a widget, at once or by a short fade.
    void SetWidgetShown(UnkGuiDisplayObject* widget, bool shown, bool at_once, f32 shown_alpha = 1.0f) {
        if (widget->field_0x130 == TargetOf(handle_0x390)->field_0x130)
            focus_hidden = !shown;
        f32 alpha = shown ? shown_alpha : 0.0f;
        if (at_once) {
            fn_71011cfba8(widget, alpha);
        } else {
            UnkRgba_lb3e5ac color = *reinterpret_cast<const UnkRgba_lb3e5ac*>(fn_71011ce4b4(widget));
            color.a = alpha;
            fn_71011ce488(widget, reinterpret_cast<const unk_gui::UnkColor*>(&color));
            fn_71011ce208(widget, 0.1f);
        }
        fn_71011cd5a0(widget);
    }

    void PlayEntryAnimation(u32 entry, const char* name) {
        if (states.Target() != entry)
            PlayAnimation(this, name);
        if (!field_0x8e8)
            PlayAnimation(TargetOf(handle_0x390), "MenuClosed");
    }
};
static_assert(__builtin_offsetof(UnkMapMenu_lb3e5ac, view) == 0x234, "layout");
static_assert(__builtin_offsetof(UnkMapMenu_lb3e5ac, handle_0x390) == 0x390, "layout");
static_assert(__builtin_offsetof(UnkMapMenu_lb3e5ac, next_mode) == 0x6f0, "layout");
static_assert(__builtin_offsetof(UnkMapMenu_lb3e5ac, states) == 0x918, "layout");

void fn_7100b3e5ac(UnkMapMenuControllerClose* controller, s32 entry, u32 mode) {
    UnkMapMenu_lb3e5ac* self = reinterpret_cast<UnkMapMenu_lb3e5ac*>(controller);
    bool at_once = mode & 1;
    bool hidden = self->view == 2;
    f32 select_alpha =
        fn_7100b41e84(reinterpret_cast<UnkMapMenuController_lb41e84*>(self)) || self->field_0x8c0 != 0 ? 1.0f : 0.35f;

    switch (entry) {
    case kAreaMap: {
        self->PlayEntryAnimation(kAreaMap, "ToAreaMap");
        fn_71011cdc30(TargetOf(self->handle_0x268), !self->field_0x261);
        SetLabel(TargetOf(self->handle_0x348), &g_unk_7172763dc0);
        if (self->teleporting) {
            UpdateMapMenuTeleportButtonLabels(reinterpret_cast<UnkMapMenuTeleport_lb44344*>(self));
        } else {
            // The callee does not read the object it is given.
            void* marker = fn_7100afd628(TargetOf(self->handle_0x240));
            SetLabel(TargetOf(self->handle_0x338), marker ? &g_unk_7172763dc8[0] : &g_unk_7172763dc8[1]);
            SetLabel(TargetOf(self->handle_0x340), &g_unk_7172763dd8);
            SetLabel(TargetOf(self->handle_0x388), self->field_0x8c0 == 0 ? &g_unk_7172763de0[0] : &g_unk_7172763de0[1]);
        }
        self->SetWidgetShown(TargetOf(self->handle_0x388), self->view == 0, at_once, select_alpha);
        self->SetWidgetShown(TargetOf(self->handle_0x338), !hidden, at_once, self->field_0x8c0 == 0 ? 1.0f : 0.35f);
        self->SetWidgetShown(TargetOf(self->handle_0x340), !hidden, at_once);
        self->SetWidgetShown(TargetOf(self->handle_0x330), !hidden, at_once);
        self->SetWidgetShown(TargetOf(self->handle_0x348), true, at_once);
        self->SetWidgetShown(TargetOf(self->handle_0x370), !hidden, at_once);
        self->SetWidgetShown(TargetOf(self->handle_0x2f8), true, at_once);
        fn_71011cdc30(TargetOf(self->handle_0x250), true);
        self->SetWidgetShown(TargetOf(self->handle_0x390), !hidden, at_once);
        bool legend = !hidden && !self->teleporting;
        self->SetWidgetShown(TargetOf(self->handle_0x300), legend, !legend);
        self->SetWidgetShown(TargetOf(self->handle_0x308), legend, !legend);
        self->SetWidgetShown(TargetOf(self->handle_0x310), legend, !legend);
        self->SetWidgetShown(TargetOf(self->handle_0x318), legend, !legend);
        self->SetWidgetShown(TargetOf(self->handle_0x320), legend, !legend);
        self->SetWidgetShown(TargetOf(self->handle_0x328), legend, !legend);
        break;
    }
    case kGlobalMap:
        self->PlayEntryAnimation(kGlobalMap, "ToGlobalMap");
        SetLabel(TargetOf(self->handle_0x338), &g_unk_7172763db0);
        SetLabel(TargetOf(self->handle_0x348), &g_unk_7172763db8);
        self->SetWidgetShown(TargetOf(self->handle_0x338), !hidden, at_once);
        self->SetWidgetShown(TargetOf(self->handle_0x348), true, at_once);
        self->SetWidgetShown(TargetOf(self->handle_0x340), !hidden, at_once);
        self->SetWidgetShown(TargetOf(self->handle_0x370), !hidden, at_once);
        self->SetWidgetShown(TargetOf(self->handle_0x2f8), true, at_once);
        self->SetWidgetShown(TargetOf(self->handle_0x388), false, at_once);
        self->SetWidgetShown(TargetOf(self->handle_0x330), false, at_once);
        self->SetWidgetShown(TargetOf(self->handle_0x390),
                             !hidden && fn_7100b37a80(static_cast<const CStrId*>(&g_unk_71727c7ff0)), at_once);
        self->SetWidgetShown(TargetOf(self->handle_0x300), false, true);
        self->SetWidgetShown(TargetOf(self->handle_0x308), false, true);
        self->SetWidgetShown(TargetOf(self->handle_0x310), false, true);
        self->SetWidgetShown(TargetOf(self->handle_0x318), false, true);
        self->SetWidgetShown(TargetOf(self->handle_0x320), false, true);
        self->SetWidgetShown(TargetOf(self->handle_0x328), false, true);
        break;
    case kDialog:
        self->SetWidgetShown(TargetOf(self->handle_0x338), false, false);
        self->SetWidgetShown(TargetOf(self->handle_0x340), false, false);
        self->SetWidgetShown(TargetOf(self->handle_0x330), false, false);
        self->SetWidgetShown(TargetOf(self->handle_0x388), false, false);
        self->SetWidgetShown(TargetOf(self->handle_0x390), false, false);
        break;
    case kModeChange: {
        self->SetWidgetShown(TargetOf(self->handle_0x338), !hidden, at_once);
        self->SetWidgetShown(TargetOf(self->handle_0x340), !hidden, at_once);
        self->SetWidgetShown(TargetOf(self->handle_0x330), !hidden, at_once);
        self->SetWidgetShown(TargetOf(self->handle_0x388), self->view == 0, at_once, select_alpha);
        self->SetWidgetShown(TargetOf(self->handle_0x390), !hidden, at_once);
        self->SetWidgetShown(TargetOf(self->handle_0x370), !hidden, at_once);
        fn_71011cdc30(TargetOf(self->handle_0x250), true);
        self->SetWidgetShown(TargetOf(self->handle_0x348), true, at_once);
        bool no_legend = hidden | (self->next_mode != kAreaMap);
        bool legend = !no_legend && !self->teleporting;
        self->SetWidgetShown(TargetOf(self->handle_0x300), legend, at_once);
        self->SetWidgetShown(TargetOf(self->handle_0x308), legend, at_once);
        self->SetWidgetShown(TargetOf(self->handle_0x310), legend, at_once);
        self->SetWidgetShown(TargetOf(self->handle_0x318), legend, at_once);
        self->SetWidgetShown(TargetOf(self->handle_0x320), legend, at_once);
        self->SetWidgetShown(TargetOf(self->handle_0x328), legend, at_once);
        break;
    }
    }
}
