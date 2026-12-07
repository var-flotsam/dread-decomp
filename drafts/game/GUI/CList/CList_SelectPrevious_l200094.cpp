// GUI::CList (tools/tu_map.py unit 2759): moves the selection to the previous selectable entry, wrapping
// to the last one, and scrolls the visible window to keep it in view. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CButton.h"
#include "game/GUI/CList.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU39.h"
#include "types.h"

struct UnkStruct_71011ff97c;

// A button entry: its label id.
struct UnkListButton_l200094 : UnkGuiDisplayObject {
    u8 pad_0x198[0x98];
    base::global::CStrId label;  // 0x230
};
static_assert(__builtin_offsetof(UnkListButton_l200094, label) == 0x230, "layout");

struct UnkListLink_l200094 {
    UnkGuiDisplayObject* item;
    UnkListLink_l200094* next;
};

struct UnkList_l200094 {
    u8 pad_0x0[0x1c8];
    u32 count;  // 0x1c8
    u8 pad_0x1cc[0x4];
    UnkListLink_l200094* head;  // 0x1d0
    u8 pad_0x1d8[0x60];
    s32 visible;  // 0x238
    s32 first;  // 0x23c
    s32 last;  // 0x240
    s32 selected;  // 0x244
    s32 previous;  // 0x248

    UnkListLink_l200094* LinkAt(u32 index) {
        UnkListLink_l200094* link = head;
        for (u32 i = 0; i < index; ++i)
            link = link->next;
        return link;
    }
    // The link at `index`, or null past the end.
    UnkListLink_l200094* FindLink(u32 index) {
        u32 n = count;
        if (index < n) {
            UnkListLink_l200094* const* at = &head;
            for (;;) {
                UnkListLink_l200094* link = *at;
                if (index == 0)
                    return link;
                at = &link->next;
                --n;
                --index;
                if (n == 0)
                    break;
            }
        }
        return nullptr;
    }
    void Apply(bool quiet) { fn_71011ff97c(reinterpret_cast<UnkStruct_71011ff97c*>(this), quiet); }
};
static_assert(__builtin_offsetof(UnkList_l200094, previous) == 0x248, "layout");

static inline bool Selectable(UnkGuiDisplayObject* item) { return item->field_0xb4 && item->field_0x181; }

// The entry as a button, or null when it is not one.
static inline UnkListButton_l200094* AsButton(UnkGuiDisplayObject* item) {
    if (item && fn_710009d50c(item->GetClass(), fn_71011be400()))
        return static_cast<UnkListButton_l200094*>(item);
    return nullptr;
}

static inline bool InputBlocked() { return fn_710002fb70(&g_unk_717271e8f8->field_0xca8); }

void fn_7101200094(UnkList_l200094* self) {
    while (self->count != 0 && !InputBlocked()) {
        if (self->selected < 0)
            self->selected = 0;
        UnkListButton_l200094* button = AsButton(self->LinkAt(self->selected)->item);
        if (button && Selectable(button))
            self->previous = self->selected;
        if (self->selected - 1 < 0) {
            if (button && button->label.data != &g_string_pool->empty) {
                fn_71011bf744(reinterpret_cast<UnkGuiButtonIds*>(button), 0);
                return;
            }
            self->selected = self->count - 1;
            while (self->selected >= 0 && !Selectable(self->LinkAt(self->selected)->item))
                self->selected--;
            self->Apply(self->selected != self->previous);
            if (self->selected > self->last) {
                UnkListLink_l200094* link = self->FindLink(self->first);
                for (s32 i = self->first; i <= self->last; ++i) {
                    fn_71011cdc30(link->item, false);
                    link = link->next;
                }
                self->last = self->selected;
                s32 first = self->selected - self->visible + 1;
                self->first = first < 0 ? 0 : first;
            }
            else {
                return;
            }
            fn_71012004ac(reinterpret_cast<UnkList_ovb0059*>(self));
            return;
        }
        self->selected = self->selected - 1;
        if (Selectable(self->LinkAt(self->selected)->item)) {
            self->Apply(true);
            if (self->selected >= self->first)
                return;
            fn_71011cdc30(self->LinkAt(self->last)->item, false);
            self->first--;
            self->last--;
            fn_71012004ac(reinterpret_cast<UnkList_ovb0059*>(self));
            return;
        }
    }
}
