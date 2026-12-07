// GUI::CGlobalMapComposition's unit (tools/tu_map.py unit 1680): counts down the map's pending-action timer;
// when it runs out, either tells the world the selected area or places and shows the accept/back prompt.
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "game/GUI/CPopUpComposition.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2747.h"
#include "types.h"

using base::global::CStrId;

struct UnkGuiDisplayObject;

// The world takes the current area's name.
void fn_7100e98658(void* world, const CStrId& area);
// The bounds of a display object, as two corners.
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
    void* object;  // 0x50
};

// A prompt callback: an object and a function to call on it.
struct UnkPromptCallback_lb2866c {
    void* object;
    char* (*function)();
};

struct UnkGlobalMap_lb2866c {
    u8 pad_0x0[0x230];
    UnkGuiDisplayObject* popup;  // 0x230
    u8 pad_0x238[0x594 - 0x238];
    s32 state;  // 0x594
    f32 timer;  // 0x598
    u8 pad_0x59c[0x14];
    UnkAreaEntry_lb2866c* entries;  // 0x5b0
    CStrId* names;                  // 0x5b8
    u32 count;                      // 0x5c0
    u8 pad_0x5c4[0x24];
    void* current;  // 0x5e8
    u8 pad_0x5f0[0x110];
    CStrId area;  // 0x700
    CStrId text;  // 0x708

    UnkAreaEntry_lb2866c* Find(const CStrId& name) {
        UnkAreaEntry_lb2866c* entry = entries;
        for (u32 i = 0; i < count; ++i, ++entry) {
            if (names[i] == name)
                return entry;
        }
        return &entries[count];
    }
    bool Contains(const CStrId& name) {
        u32 i = 0;
        for (; i < count; ++i) {
            if (names[i] == name)
                break;
        }
        return &entries[i] != &entries[count];
    }
    UnkAreaEntry_lb2866c* EntryOf(const CStrId& name) {
        CStrId key(name);
        return Contains(key) ? Find(key) : nullptr;
    }
};
static_assert(__builtin_offsetof(UnkGlobalMap_lb2866c, text) == 0x708, "UnkGlobalMap_lb2866c layout");

static inline void Bounds(void* object, UnkPoint_lb2866c* min, UnkPoint_lb2866c* max) {
    fn_71011d0040(static_cast<char*>(object), reinterpret_cast<char*>(min), reinterpret_cast<char*>(max));
}

static inline f32 Min(f32 a, f32 b) { return a < b ? a : b; }

// Where the prompt goes: off the area and the current marker, whichever side has room.
static inline f32 PromptOffset(f32 top, f32 bottom) {
    if (top > 0.4f)
        return top - Min((bottom - 0.2f) * 0.5f, 0.15f) - 0.5f;
    if (bottom < 0.8f)
        return bottom + Min((0.9f - bottom) * 0.5f, 0.15f) - 0.5f;
    return 0.0f;
}

void fn_7100b2866c(UnkGlobalMap_lb2866c* self, f32 dt) {
    bool expired = false;
    if (self->timer > 0.0f) {
        self->timer -= dt;
        expired = self->timer <= 0.0f;
    }
    switch (self->state) {
    case 1:
        if (!expired)
            return;
        fn_7100e98658(g_unk_7101d47310->field_0x2228, self->area);
        self->state = 2;
        self->timer = 1.0f;
        break;
    case 2:
        if (!expired)
            return;
        if (self->popup) {
            f32 offset;
            {
                UnkPoint_lb2866c area_min = {};
                UnkPoint_lb2866c area_max = {};
                UnkAreaEntry_lb2866c* entry = self->EntryOf(self->area);
                Bounds(entry->object, &area_min, &area_max);
                UnkPoint_lb2866c marker_min = {};
                UnkPoint_lb2866c marker_max = {};
                Bounds(self->current, &marker_min, &marker_max);
                f32 top = marker_min.y < area_min.y ? marker_min.y : area_min.y;
                f32 bottom = marker_max.y > area_max.y ? marker_max.y : area_max.y;
                offset = PromptOffset(top, bottom) + 0.4f;
            }
            fn_71011ccd20(self->popup, offset);
            CStrId back("#GUI_B_BACK", true);
            CStrId accept("#GUI_A_ACCEPT", true);
            UnkPromptCallback_lb2866c accept_callback = {self, fn_7100b2bc08};
            UnkPromptCallback_lb2866c back_callback = {self, fn_7100b2bc44};
            CPopUpComposition_ShowAcceptBackPrompt(reinterpret_cast<UnkGuiComposition_ovb0090*>(self->popup), &self->text,
                                                   &accept, &back,
                                                   reinterpret_cast<const UnkMapCallback_ovb0090*>(&accept_callback),
                                                   reinterpret_cast<const UnkMapCallback_ovb0090*>(&back_callback), 0, -1.0f);
        }
        self->state = 3;
        self->timer = -1.0f;
        break;
    }
}
