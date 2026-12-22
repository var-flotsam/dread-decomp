// GUI::CMissionLog (unit 1706): the log's set-up after the base composition's. It finds the scroll bar
// composition and its two parts, keeps weak handles on the buttons and arrows it finds by name, makes
// the objectives list and the entries label when missing, and labels the close button "close" or "back".
// Names and layouts are placeholders.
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
struct UnkLabel321_lb55efc : UnkTunableLabelView_b0266 {
    u8 pad_0x1[0x321 - sizeof(UnkTunableLabelView_b0266)];
    bool field_0x321;
};
struct UnkMissionLog_lb55efc;
void fn_7100b56980(UnkMissionLog_lb55efc* self);

struct UnkMissionLog_lb55efc : UnkGuiDisplayObjectContainer {
    u8 pad_0x198[0x238 - 0x198];
    UnkGuiDisplayObject* objectives;  // 0x238
    UnkGuiDisplayObject* entries;  // 0x240
    u8 pad_0x248[0x2a4 - 0x248];
    bool field_0x2a4;
    u8 pad_0x2a5[0x2b8 - 0x2a5];
    UnkGuiDisplayObject* scroll_bar;  // 0x2b8
    UnkGuiDisplayObject* scroll_part_a;  // 0x2c0
    UnkGuiDisplayObject* scroll_part_b;  // 0x2c8
    u8 pad_0x2d0[0x2d8 - 0x2d0];
    WeakHandle* handles[6];  // 0x2d8
};
static_assert(__builtin_offsetof(UnkMissionLog_lb55efc, handles) == 0x2d8, "layout");

// `object` when it is a GUI::CDisplayObjectContainer, else null.
static inline UnkGuiDisplayObject* AsContainer(UnkGuiDisplayObject* object) {
    return object && fn_710009d50c(object->GetClass(), fn_71011d7b84()) ? object : nullptr;
}

// `object` when it is a GUI::CDisplayObject, else null.
static inline UnkGuiDisplayObject* AsObject(UnkGuiDisplayObject* object) {
    return object && fn_710009d50c(object->GetClass(), fn_71011c3868()) ? object : nullptr;
}

// Makes `slot` refer to the weak handle of `target`.
static inline void Keep(WeakHandle** slot, UnkGuiDisplayObject* target) {
    if (target)
        AssignRef(slot, GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(target)));
}

static inline void Register(UnkGuiRoot* root, UnkGuiDisplayObject* object, const CStrId& name) {
    object->vf_0x18();
    auto* v = reinterpret_cast<UnkTunableLabelView_b0266*>(object);
    v->name = name;
    if (!v->field_0x187 &&
        (v->field_0x188 || v->field_0x184 ||
         (fn_71011cde14(object)->field_0x3c && (fn_71011ceac0(object) || fn_71011ceb34(object)))))
        fn_71011b5598(root, object);
}

static inline UnkGuiDisplayObject* Lookup(UnkMissionLog_lb55efc* self, const CRntString& path) {
    return fn_71011d9508(self, reinterpret_cast<const char* const*>(&path));
}

void fn_7100b55efc(UnkMissionLog_lb55efc* self) {
    fn_71011d9b3c(reinterpret_cast<UnkPanel_71011dfeb0*>(self));
    self->field_0x2a4 = false;
    if (!self->scroll_bar) {
        {
            CRntString path("Content.ScrollBarComposition");
            self->scroll_bar = AsContainer(Lookup(self, path));
        }
        self->scroll_part_b = fn_71011d94d4(static_cast<UnkGuiDisplayObjectContainer*>(AsContainer(self->scroll_bar)), g_unk_7172765010);
        self->scroll_part_a = fn_71011d94d4(static_cast<UnkGuiDisplayObjectContainer*>(AsContainer(self->scroll_bar)), g_unk_7172765018);
    }
    Keep(&self->handles[0], fn_71011d94d4(self, g_unk_7172765020));
    Keep(&self->handles[1], fn_71011d94d4(self, g_unk_7172765028));
    Keep(&self->handles[2], fn_71011d94d4(self, g_unk_7172765030));
    Keep(&self->handles[3], fn_71011d94d4(self, g_unk_7172765038));
    {
        CRntString path("Content.ContinueDown");
        if (UnkGuiDisplayObject* down = AsObject(Lookup(self, path)))
            Keep(&self->handles[4], down);
    }
    {
        CRntString path("Content.ContinueUp");
        if (UnkGuiDisplayObject* up = AsObject(Lookup(self, path)))
            Keep(&self->handles[5], up);
    }
    if (!self->objectives || !self->entries) {
        UnkGuiDisplayObject* content;
        {
            CRntString path("Content.ListComposition");
            content = AsContainer(Lookup(self, path));
        }
        UnkGuiRoot* root = g_unk_717271e8f8;
        auto* list = static_cast<UnkGuiDisplayObject*>(AllocateObject(0x268, 0xc));
        fn_71011ff474(list);
        if (list)
            Register(root, list, g_unk_7172765040);
        self->objectives = list;
        fn_71011d968c(content, list);
        root = g_unk_717271e8f8;
        auto* label = static_cast<UnkGuiDisplayObject*>(AllocateObject(0x340, 0xc));
        fn_71011ebdb4(reinterpret_cast<UnkStruct_71011ebdb4*>(label));
        if (label)
            Register(root, label, g_unk_7172765048);
        self->entries = label;
        reinterpret_cast<UnkLabel321_lb55efc*>(label)->field_0x321 = true;
        fn_71011d968c(content, self->entries);
    }
    const char* text = nullptr;
    if (fn_7100deabc4(g_unk_7101d47310))
        text = "#GUI_MAPMENU_LABEL_CLOSE";
    else if (fn_7100deac24(g_unk_7101d47310))
        text = "#GUI_MAPMENU_LABEL_BACK";
    if (text) {
        WeakHandle* handle = self->handles[3];
        fn_71011ec424(handle ? reinterpret_cast<UnkGuiDisplayObject*>(handle->target) : nullptr, CRntString(text));
    }
    fn_7100b56980(self);
}
