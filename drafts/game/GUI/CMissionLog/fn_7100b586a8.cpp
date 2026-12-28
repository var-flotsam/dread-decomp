// GUI::CMissionLog (unit 1706): the log's event handler. After the base handler it routes the
// page events to the shown list, moves the focus between the two pages and updates the scroll
// arrows and the page bar.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU2747.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "game/GUI/CAmiiboComposition.h"
#include "types.h"

struct UnkMissionLogEvent_lb586a8 {
    u8 pad_0x0[8];
    s32 kind;  // 0x8
    u8 pad_0xc[0x1a - 0xc];
    bool handled;  // 0x1a
};

struct UnkMissionLogRef_lb586a8 {
    u8 pad_0x0[0x10];
    UnkGuiDisplayObject* target;  // 0x10
};

struct UnkMissionLogObjectives_lb586a8 : UnkGuiDisplayObject {
    u8 pad_0x198[0xb5 - 0x8];
};

struct UnkMissionLogNode_lb586a8 {
    s32 kind;  // 0x0
    u8 pad_0x4[0x14];
    s32 count;  // 0x18
    u8 pad_0x1c[0x38 - 0x1c];
};

struct UnkMissionLogPane_lb586a8 {
    void** vtable;
    u8 pad_0x8[0xb5 - 8];
    bool shown;  // 0xb5
    u8 pad_0xb6[0x18c - 0xb6];
    s32 count_0x18c;  // 0x18c
    s32 page_0x190;  // 0x190
    u8 pad_0x194[0x1c8 - 0x194];
    s32 count;  // 0x1c8
    u8 pad_0x1cc[0x244 - 0x1cc];
    s32 page;  // 0x244
};

struct UnkMissionLog_lb586a8 {
    void** vtable;
    u8 pad_0x8[0x238 - 8];
    UnkMissionLogPane_lb586a8* objectives;  // 0x238
    UnkMissionLogPane_lb586a8* tutorials;  // 0x240
    UnkMissionLogNode_lb586a8* nodes;  // 0x248
    u32 node_count;  // 0x250
    u8 pad_0x254[0x2a0 - 0x254];
    f32 delay;  // 0x2a0
    UnkMissionLogNode_lb586a8* current;  // 0x2a8
    s32 index;  // 0x2b0
    u8 pad_0x2b4[4];
    UnkMissionLogPane_lb586a8* page_counter;  // 0x2b8
    u8 pad_0x2c0[8];
    UnkGuiDisplayObject* page_bar;  // 0x2c8
    f32 page_step;  // 0x2d0
    u8 pad_0x2d4[0x2f8 - 0x2d4];
    UnkMissionLogRef_lb586a8* next_arrow;  // 0x2f8
    UnkMissionLogRef_lb586a8* prev_arrow;  // 0x300
};

static inline UnkGuiDisplayObject* Get(UnkMissionLogRef_lb586a8* ref) {
    return ref ? ref->target : nullptr;
}

static inline void SendEvent(UnkGuiDisplayObject* object, const char* name, bool flag) {
    reinterpret_cast<void (***)(UnkGuiDisplayObject*, const char*, bool)>(object)[0][0x1e8 / 8](object, name, flag);
}

static inline void ShowArrow(UnkMissionLogRef_lb586a8* const& arrow) {
    fn_71011cdc30(Get(arrow), true);
    SendEvent(Get(arrow), "ContinueArrowLoop", false);
}

void fn_7100b586a8(UnkMissionLog_lb586a8* self, UnkMissionLogEvent_lb586a8* event) {
    fn_71011cf39c(reinterpret_cast<UnkChangeMenuStateButton_b48a3*>(self),
                  reinterpret_cast<UnkGuiEvent_b48a3*>(event));
    UnkMissionLogPane_lb586a8* objectives = self->objectives;
    bool shown = objectives->shown;
    bool handled = false;
    if (shown) {
        switch (event->kind) {
        case 17:
            if (!self->current) {
                if (self->node_count && objectives->page >= 0) {
                    self->current = &self->nodes[self->node_count + ~objectives->page];
                    if (self->current->kind != 1) {
                        self->current = nullptr;
                        event->handled = true;
                        return;
                    }
                }
            }
            event->handled = true;
            return;
        case 21:
            fn_7100fc9d78(g_unk_717275c380, &g_unk_71729f0178, self->tutorials);
            fn_71011cdc30(reinterpret_cast<UnkGuiDisplayObject*>(objectives), false);
            SendEvent(reinterpret_cast<UnkGuiDisplayObject*>(self), "TutorialsSelected", false);
            fn_71011cdc30(reinterpret_cast<UnkGuiDisplayObject*>(self->tutorials), true);
            fn_71011cf2a4(reinterpret_cast<UnkGuiDisplayObject*>(self->tutorials), true);
            fn_71011b6bbc(g_unk_717271e8f8, reinterpret_cast<UnkGuiDisplayObject*>(self->tutorials), false);
            {
                f32 step = *reinterpret_cast<f32*>(reinterpret_cast<u8*>(self->page_counter) + 0x8c) /
                           (f32)self->tutorials->count_0x18c;
                self->page_step = step;
                s32 page = self->tutorials->page_0x190;
                fn_71011cca3c(self->page_bar, step * (f32)page);
                ShowArrow(self->next_arrow);
                if (page < self->tutorials->count_0x18c)
                    ShowArrow(self->prev_arrow);
            }
            event->handled = true;
            return;
        case 8:
        case 16:
            reinterpret_cast<void (*)(void*, void*)>(objectives->vtable[0xb8 / 8])(objectives, event);
            handled = true;
            break;
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            break;
        }
    } else {
        s32 kind = event->kind;
        if (kind == 8 || kind == 16) {
            reinterpret_cast<void (*)(void*, void*)>(self->tutorials->vtable[0x158 / 8])(self->tutorials, event);
            handled = true;
        } else if (kind == 22) {
            fn_7100fc9d78(g_unk_717275c380, &g_unk_71729f0178, nullptr);
            fn_71011cdc30(reinterpret_cast<UnkGuiDisplayObject*>(self->tutorials), false);
            SendEvent(reinterpret_cast<UnkGuiDisplayObject*>(self), "EventsSelected", false);
            fn_71011cdc30(reinterpret_cast<UnkGuiDisplayObject*>(objectives), true);
            fn_71011cf2a4(reinterpret_cast<UnkGuiDisplayObject*>(objectives), true);
            fn_71011b6bbc(g_unk_717271e8f8, reinterpret_cast<UnkGuiDisplayObject*>(objectives), false);
            s32 count = objectives->count;
            self->page_step = *reinterpret_cast<f32*>(reinterpret_cast<u8*>(self->page_counter) + 0x8c) / (f32)(count - 1);
            s32 page = objectives->page;
            fn_71011cca3c(self->page_bar, self->page_step * (f32)page);
            ShowArrow(self->prev_arrow);
            if (page + 1 < count)
                ShowArrow(self->next_arrow);
            event->handled = true;
            return;
        }
    }
    if ((event->kind | 8) == 15) {
        if (shown)
            reinterpret_cast<void (*)(void*, void*)>(objectives->vtable[0xb8 / 8])(objectives, event);
        else
            reinterpret_cast<void (*)(void*, void*)>(self->tutorials->vtable[0x150 / 8])(self->tutorials, event);
        handled = true;
    }
    if (self->page_counter->shown && handled) {
        s32 page = shown ? objectives->page : self->tutorials->page_0x190;
        s32 count = shown ? objectives->count : self->tutorials->count_0x18c;
        if (page + 1 == count) {
            fn_71011cdc30(Get(self->next_arrow), false);
        } else {
            ShowArrow(self->next_arrow);
        }
        fn_71011cdc30(Get(self->prev_arrow), page >= 1);
        fn_71011cca3c(self->page_bar, self->page_step * (f32)page);
        // The event is named by its reflected type object.
        fn_7100fc9d78(g_unk_717275c380, reinterpret_cast<UnkStateKey*>(&g_unk_71729f0298), self);
        event->handled = true;
    }
}
