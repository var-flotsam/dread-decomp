// GUI::CGlobalMapComposition's unit (tools/tu_map.py unit 1680): counts down the map's pending-action delay;
// then either tells the world the selected area or places and shows the accept/back prompt.
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "game/GUI/CPopUpComposition.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2747.h"
#include "types.h"

using base::global::CStrId;

struct UnkGuiDisplayObject;

void fn_7100e98658(char* p0, char* p1);
char* fn_71011d0040(char* p0, char* p1, char* p2);
char* fn_7100b2bc08();
char* fn_7100b2bc44();

struct UnkPoint_lb2866c {
    f32 x;
    f32 y;
};

// An area's entry: its display object at +0x50.
struct UnkAreaEntry_lb2866c {
    u8 pad_0x0[0x50];
    UnkGuiDisplayObject* object;  // 0x50
};
static_assert(sizeof(UnkAreaEntry_lb2866c) == 0x58, "UnkAreaEntry_lb2866c layout");

// A prompt callback: an object and a function to call on it.
struct UnkPromptCallback_lb2866c {
    void* object;
    char* (*function)();

    UnkPromptCallback_lb2866c(void* object, char* (*function)()) : object(object), function(function) {}
    UnkPromptCallback_lb2866c(const UnkPromptCallback_lb2866c& other) : object(other.object), function(other.function) {}
};

struct UnkGlobalMap_lb2866c {
    u8 pad_0x0[0x230];
    UnkGuiDisplayObject* popup;  // 0x230
    u8 pad_0x238[0x594 - 0x238];
    s32 state;  // 0x594
    f32 delay;  // 0x598
    u8 pad_0x59c[0x14];
    UnkAreaEntry_lb2866c* entries;  // 0x5b0
    CStrId* names;                  // 0x5b8
    u32 count;                      // 0x5c0
    u8 pad_0x5c4[0x24];
    UnkGuiDisplayObject* current;  // 0x5e8
    u8 pad_0x5f0[0x110];
    CStrId area;  // 0x700
    CStrId text;  // 0x708

    UnkAreaEntry_lb2866c* Find(const CStrId& name) const {
        for (u32 i = 0; i < count; ++i) {
            if (names[i] == name)
                return &entries[i];
        }
        return &entries[count];
    }
    UnkAreaEntry_lb2866c* End() const { return &entries[count]; }
    UnkAreaEntry_lb2866c* EntryOf(CStrId name) const {
        return Find(name) != End() ? Find(name) : nullptr;
    }
};
static_assert(__builtin_offsetof(UnkGlobalMap_lb2866c, text) == 0x708, "UnkGlobalMap_lb2866c layout");

static inline void Bounds(UnkGuiDisplayObject* object, UnkPoint_lb2866c* min, UnkPoint_lb2866c* max) {
    fn_71011d0040(reinterpret_cast<char*>(object), reinterpret_cast<char*>(min), reinterpret_cast<char*>(max));
}

// Where the prompt goes: off the area and the current marker, whichever side has room.
static inline f32 PromptOffset(f32 top, f32 bottom) {
    if (top > 0.4f)
        return top - __builtin_fminf((bottom - 0.2f) * 0.5f, 0.15f) - 0.5f;
    if (bottom < 0.8f)
        return bottom + __builtin_fminf((0.9f - bottom) * 0.5f, 0.15f) - 0.5f;
    return 0.0f;
}

// Shows the accept/back prompt with its two callbacks.
static inline void AskAcceptBack(UnkGuiComposition_ovb0090* gui, const CStrId* text, const CStrId* accept, const CStrId* back,
                                 UnkPromptCallback_lb2866c on_accept, UnkPromptCallback_lb2866c on_back) {
    CPopUpComposition_ShowAcceptBackPrompt(gui, text, accept, back, reinterpret_cast<const UnkMapCallback_ovb0090*>(&on_accept),
                                           reinterpret_cast<const UnkMapCallback_ovb0090*>(&on_back), 0, -1.0f);
}

void fn_7100b2866c(UnkGlobalMap_lb2866c* self, f32 dt) {
    bool expired = false;
    if (self->delay > 0.0f) {
        self->delay -= dt;
        expired = self->delay <= 0.0f;
    }
    switch (self->state) {
    case 1:
        if (!expired)
            return;
        fn_7100e98658(static_cast<char*>(g_unk_7101d47310->field_0x2228), reinterpret_cast<char*>(&self->area));
        self->state = 2;
        self->delay = 1.0f;
        break;
    case 2:
        if (!expired)
            return;
        if (self->popup) {
            f32 offset;
            {
                UnkPoint_lb2866c area_min = {};
                UnkPoint_lb2866c area_max = {};
                const UnkAreaEntry_lb2866c* entry = self->EntryOf(self->area);
                Bounds(entry->object, &area_min, &area_max);
                UnkPoint_lb2866c marker_min = {};
                UnkPoint_lb2866c marker_max = {};
                Bounds(self->current, &marker_min, &marker_max);
                const f32 top = marker_min.y < area_min.y ? marker_min.y : area_min.y;
                const f32 bottom = marker_max.y > area_max.y ? marker_max.y : area_max.y;
                offset = PromptOffset(top, bottom) + 0.4f;
            }
            fn_71011ccd20(self->popup, offset);
            CStrId back("#GUI_B_BACK", true);
            CStrId accept("#GUI_A_ACCEPT", true);
            AskAcceptBack(reinterpret_cast<UnkGuiComposition_ovb0090*>(self->popup), &self->text, &accept, &back,
                          UnkPromptCallback_lb2866c(self, fn_7100b2bc08), UnkPromptCallback_lb2866c(self, fn_7100b2bc44));
        }
        self->state = 3;
        self->delay = -1.0f;
        break;
    }
}
