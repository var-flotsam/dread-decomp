// GUI::CCustomMarkersDialog's unit (tools/tu_map.py unit 1660): the dialog's event handler. On an event of
// kind 2 it sets up its marker list, then (unless a marker is selected) refreshes its buttons and counter
// from the world's markers, shows itself and tells the GUI sound selector. Names and layouts are placeholders.
#include "base/global/CRntString.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CDisplayObjectContainer.h"
#include "game/GUI/CLabel.h"
#include "game/GUI/CList.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiEvent_b49.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU57.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "game/GUI/CAmiiboComposition.h"
#include "../../../game_aca57c/UnkBufferString.h"
#include "types.h"

struct UnkCustomMarkersDialog_ovb0124;
void fn_7100afd294(UnkCustomMarkersDialog_ovb0124* self);

bool fn_7100ea53f0(char* p0);
u32 fn_7100ea5a20(char* p0);
u32 fn_7100ea5a38(char* p0);
struct UnkMissionLogName_ovb0079;
void fn_710007f688(UnkMissionLogName_ovb0079* self, u32 value);
char* fn_7101201558(char* p0, u32 p1);
char* fn_7101201658(char* p0);

struct UnkMarkersEvent_ovb0124;
extern UnkMarkersEvent_ovb0124 g_unk_717275d468 __attribute__((visibility("hidden")));

struct UnkMarkersHashed_lafda88 {
    u8 pad_0x0[0x30];
    u64 hash;  // 0x30
};
extern UnkMarkersHashed_lafda88* g_unk_717275d400 __attribute__((visibility("hidden")));

// A handle to a GUI object.
struct UnkMarkersHandle_lafda88 {
    u8 pad_0x0[0x10];
    UnkGuiDisplayObject* object;  // 0x10
};

struct UnkMarkersList_lafda88 {
    u8 pad_0x0[0x230];
    f32 field_0x230;
    f32 field_0x234;
};

struct UnkMarkersDialog_lafda88 {
    void** vtable;
    u8 pad_0x8[0x228];
    UnkMarkersHandle_lafda88* counter;     // 0x230
    UnkMarkersHandle_lafda88* edit;        // 0x238
    UnkMarkersHandle_lafda88* delete_all;  // 0x240
    UnkMarkersHandle_lafda88* add;         // 0x248
    u8 pad_0x250[0x10];
    UnkMarkersHandle_lafda88** buttons;    // 0x260
    u32 button_count;                      // 0x268
    u8 pad_0x26c[0x294 - 0x26c];
    s32 selected;      // 0x294
    u32 pending;       // 0x298
    bool has_markers;  // 0x29c
};
static_assert(__builtin_offsetof(UnkMarkersDialog_lafda88, has_markers) == 0x29c, "layout");

void fn_7100afd74c(UnkMarkersDialog_lafda88* self);

static inline UnkGuiDisplayObject* Get(UnkMarkersHandle_lafda88* handle) {
    return handle ? handle->object : nullptr;
}

// Enables or disables a button and plays the matching animation; a disabled one fades to `disabled_alpha`.
static inline void Refresh(UnkGuiDisplayObject* button, bool enabled, f32 disabled_alpha) {
    fn_71011cf2a4(button, enabled);
    (*reinterpret_cast<void (***)(UnkGuiDisplayObject*, const char*, bool)>(button))[0x1e8 / 8](
        button, enabled ? "OnFocusLost" : "Unavailable", false);
    fn_71011ce488(button, reinterpret_cast<const unk_gui::UnkColor*>(button->field_0xa0));
    fn_71011cec68(button, enabled ? 1.0f : disabled_alpha);
    fn_71011ce208(button, 0.1f);
    fn_71011cd5a0(button);
}

void fn_7100afda88(UnkMarkersDialog_lafda88* self, UnkGuiEvent_b49* event) {
    auto* container = reinterpret_cast<UnkGuiDisplayObject*>(self);
    fn_71011d99e4(container, event);
    if (event->kind != 2)
        return;
    UnkGuiDisplayObject* list = fn_71011d98ec(container, g_unk_717275d400->hash);
    if (!list || !fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(list->GetClass()),
                                reinterpret_cast<const base::reflection::CType*>(fn_71011fe904())))
        return;
    auto* list_view = reinterpret_cast<UnkMarkersList_lafda88*>(list);
    list_view->field_0x230 = 0.02f;
    list_view->field_0x234 = 0.02f;
    fn_71012004ac(reinterpret_cast<UnkList_ovb0059*>(list));
    char* world = static_cast<char*>(g_unk_7101d47310->field_0x2228);
    fn_7100afd74c(self);
    if (self->selected != -1) {
        fn_71011cdc30(container, false);
        fn_7100afd294(reinterpret_cast<UnkCustomMarkersDialog_ovb0124*>(self));
        return;
    }

    if (UnkGuiDisplayObject* add = Get(self->add))
        Refresh(add, false, 0.0f);

    if (Get(self->counter)) {
        UnkBufferString<0x80, g_unk_7101a1b750> text;
        fn_710007f634(text.Str(), fn_7100ea5a20(world));
        CRntString_AppendCString(text.Str(), "/");
        fn_710007f688(reinterpret_cast<UnkMissionLogName_ovb0079*>(text.Str()), 6);
        fn_71011ec424(Get(self->counter), *text.Str());
    }

    bool can_edit = fn_7100ea53f0(world);
    if (UnkGuiDisplayObject* edit = Get(self->edit))
        Refresh(edit, can_edit, 0.35f);

    s32 count = fn_7100ea5a38(world);
    self->has_markers = count > 0;
    if (UnkGuiDisplayObject* delete_all = Get(self->delete_all))
        Refresh(delete_all, count > 0, 0.35f);

    UnkMarkersHandle_lafda88** end = self->buttons + self->button_count;
    for (UnkMarkersHandle_lafda88** it = self->buttons; it != end; ++it) {
        if (UnkGuiDisplayObject* button = Get(*it))
            Refresh(button, can_edit, 0.8f);
    }

    fn_7101201558(reinterpret_cast<char*>(list), false);
    fn_7101201658(reinterpret_cast<char*>(list));
    fn_71011cdc30(container, true);
    reinterpret_cast<void (*)(UnkMarkersDialog_lafda88*, UnkMarkersEvent_ovb0124*)>(self->vtable[0x1f0 / 8])(
        self, &g_unk_717275d468);
    fn_71011cf2a4(container, true);
    fn_71011b6bbc(g_unk_717271e8f8, container, false);
    fn_7100fc9d78(g_unk_717275c380, &g_unk_71729f0178, self);
}
