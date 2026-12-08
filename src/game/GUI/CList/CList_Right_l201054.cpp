// GUI::CList unit (tools/tu_map.py unit 2759): "right" pressed on the list. A list that sends its input
// on raises a kind-0x11 event naming the selected entry and "Right"; otherwise the selected button steps
// its label. Names and layouts are placeholders.
#include "../../../game_s7/PropertyBagS7.h"
#include "base/UnkNamedRegistry.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CButton.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiEvent.h"
#include "game/UnkTU1674.h"
#include "types.h"

using base::global::CStrId;

struct UnkListButton_l201054;

struct UnkListButtonVtable_l201054 {
    void* slots[0x4e];
    void (*ResetLabel)(UnkListButton_l201054* self, u32 state);  // 0x270
};

// A button entry: its id and the label ids of its states.
struct UnkListButton_l201054 {
    UnkListButtonVtable_l201054* vtable;
    u8 pad_0x8[0x128];
    CStrId name;  // 0x130
    u8 pad_0x138[0xf8];
    CStrId labels[4];  // 0x230
};
static_assert(__builtin_offsetof(UnkListButton_l201054, labels) == 0x230, "labels");

struct UnkListLink_l201054 {
    UnkGuiDisplayObject* item;
    UnkListLink_l201054* next;
};

struct UnkList_l201054 {
    void** vtable;
    u8 pad_0x8[0xb0];
    u8 handlers[0x110];  // 0xb8
    u32 count;           // 0x1c8
    u8 pad_0x1cc[0x4];
    UnkListLink_l201054* head;  // 0x1d0
    u8 pad_0x1d8[0x6c];
    s32 selected;  // 0x244
    s32 previous;  // 0x248
    u8 pad_0x24c[0x14];
    bool sendsInput;  // 0x260

    UnkListLink_l201054* LinkAt(u32 index) {
        UnkListLink_l201054* link = head;
        for (u32 i = 0; i < index; ++i)
            link = link->next;
        return link;
    }
};
static_assert(__builtin_offsetof(UnkList_l201054, sendsInput) == 0x260, "sendsInput");

struct UnkGuiEventData_ovb0182;
struct UnkButtonLabels_l1c06a4;

bool fn_71011c06a4(UnkButtonLabels_l1c06a4* self, u32 state);

// The entry as a button, or null when it is not one.
static inline UnkListButton_l201054* AsButton(UnkGuiDisplayObject* item) {
    if (item && fn_710009d50c(item->GetClass(), fn_71011be400()))
        return reinterpret_cast<UnkListButton_l201054*>(item);
    return nullptr;
}

// The id table's id at `index`.
inline const CStrId& TableId(u32 index) {
    return base::reflection::refl_GetStrIdTable<0x7100031894>().ids[index];
}

// An id's text, counting the read.
inline const char* Text(const CStrId& id) {
    ++id.data->reads;
    const char* text = id.data->string.data;
    return text ? text : g_empty_text;
}

void fn_7101201054(UnkList_l201054* self) {
    if (self->count == 0)
        return;
    if (self->selected < 0)
        self->selected = 0;
    UnkListButton_l201054* button = AsButton(self->LinkAt(self->selected)->item);
    if (self->sendsInput) {
        PropertyBag bag;
        fn_710050e4dc(&bag, TableId(0x3ec), Text(button->name));
        {
            const CStrId& key = TableId(0xcb);
            base::UnkNamedEntry direction;
            CRntString_ConstructFromCString(&direction, "Right");
            const char* text = reinterpret_cast<base::global::CRntString*>(&direction)->data;
            fn_710050e4dc(&bag, key, text ? text : g_empty_text);
            CRntString_Destroy(reinterpret_cast<base::global::CRntString*>(&direction));
        }
        s32 kind = 0x11;
        UnkGuiEvent ev;
        fn_710120235c(&ev, reinterpret_cast<UnkGuiDisplayObject*>(self), &kind, &bag);
        DispatchEventToHandlersForKey(self->handlers, reinterpret_cast<UnkGuiEventData_ovb0182*>(&ev));
        fn_7101202488(&ev);
        return;
    }
    if (!button)
        return;
    if (button->labels[3].data == &g_string_pool->empty) {
        button->vtable->ResetLabel(button, 1);
        return;
    }
    if (fn_71011c06a4(reinterpret_cast<UnkButtonLabels_l1c06a4*>(button), 2)) {
        self->previous = self->selected;
        fn_71011bf744(reinterpret_cast<UnkGuiButtonIds*>(button), 2);
    }
}
