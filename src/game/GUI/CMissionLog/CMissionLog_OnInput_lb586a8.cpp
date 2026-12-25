// GUI::CMissionLog (unit 1706): the log's input event handler. The confirm event opens the selected event's next
// page in the dialog, two more switch between the events and the tutorials, and the list events go to the list
// shown and bring the page bar and the scroll arrows up to date.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "game/GUI/CDialogComposition.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/CTutoEnterLogicAction.h"
#include "game/GUI/CAmiiboComposition.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkMissionLogTarget_ovb0079.h"
#include "game/UnkTU2747.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

#define HIDDEN __attribute__((visibility("hidden")))

using base::global::CRntString;
using base::global::CStrId;
using base::global::StrIdBase;

struct UnkDlgId_ovb0069;
struct UnkGuiFocusUser318;
struct UnkWideStr_0x20;

extern HIDDEN StrIdBase g_unk_7172765008[22];  // the unit's names; the first is "MissionLogInput"
extern HIDDEN CStrId g_unk_7172765060;  // "OnPageClose"
extern HIDDEN CStrId g_unk_7172765068;  // "toDialog"
extern HIDDEN CStrId g_unk_7172765070;  // "#TERM_CHARACTER_ADAM"
extern HIDDEN CStrId g_unk_7172765078;  // "#TERM_CHARACTER_PROFESSOR"
extern HIDDEN CStrId g_unk_7172765080;  // "toMissionLog"
extern HIDDEN CStrId g_unk_7172765088[2];  // "#CAPTION_PROFESSOREVENT_PAGE_23" and "..._24"
extern HIDDEN CStrId g_unk_7172765098;  // "#TERM_CHARACTER_SAMUS"
extern HIDDEN CStrId g_unk_71727650a0;  // "OnPageOpen"



void fn_7100b01c08(void* self, const UnkDlgId_ovb0069* text);  // Sets the dialog's speaker.
void fn_7100b021fc(UnkGuiFocusUser318* self);

void fn_7100b5cec0(UnkGuiDisplayObject* self);
void fn_7100b5cf1c(UnkGuiDisplayObject* self);

// A callback of the log.
static inline UnkDialogCallback Callback(UnkGuiDisplayObject* object, void (*fn)(UnkGuiDisplayObject*)) {
    return UnkDialogCallback(object, reinterpret_cast<void (*)(void*)>(fn));
}

struct UnkLogEvent_lb586a8 {
    u8 pad_0x0[0x8];
    s32 kind;  // 0x8
    u8 pad_0xc[0x1a - 0xc];
    bool handled;  // 0x1a
};

// A reference to a display object of the log's layout.
struct UnkLogRef_lb586a8 {
    u8 pad_0x0[0x10];
    UnkGuiDisplayObject* target;  // 0x10
};

// The list of events.
struct UnkLogEvents_lb586a8 {
    u8 pad_0x0[0xb5];
    bool shown;  // 0xb5
    u8 pad_0xb6[0x1c8 - 0xb6];
    s32 count;  // 0x1c8
    u8 pad_0x1cc[0x244 - 0x1cc];
    s32 page;  // 0x244

    UnkGuiDisplayObject* Object() { return reinterpret_cast<UnkGuiDisplayObject*>(this); }
};

// The list of tutorials.
struct UnkLogTutorials_lb586a8 {
    u8 pad_0x0[0x18c];
    s32 count;  // 0x18c
    s32 page;  // 0x190

    UnkGuiDisplayObject* Object() { return reinterpret_cast<UnkGuiDisplayObject*>(this); }
};

struct UnkLogCounter_lb586a8 {
    u8 pad_0x0[0x8c];
    f32 length;  // 0x8c
    u8 pad_0x90[0xb5 - 0x90];
    bool shown;  // 0xb5
};

// An event of the log and its pages.
struct UnkLogRecord_lb586a8 {
    s32 kind;
    CStrId id;
    CStrId* pages;  // 0x10
    u32 count;
    u8 pad_0x1c[0x38 - 0x1c];

    const CStrId& Page(u32 index) const { return pages[index]; }
};
static_assert(sizeof(UnkLogRecord_lb586a8) == 0x38, "layout");

struct UnkLog_lb586a8 : UnkGuiDisplayObject {
    u8 pad_0x198[0x238 - 0x198];
    UnkLogEvents_lb586a8* events;        // 0x238
    UnkLogTutorials_lb586a8* tutorials;  // 0x240
    UnkLogRecord_lb586a8* records;       // 0x248
    u32 record_count;                    // 0x250
    u8 pad_0x254[0x298 - 0x254];
    UnkMissionLogTarget_ovb0079* dialog;  // 0x298
    f32 delay;                            // 0x2a0
    u8 pad_0x2a4[4];
    UnkLogRecord_lb586a8* record;  // 0x2a8
    s32 page;                      // 0x2b0
    u8 pad_0x2b4[4];
    UnkLogCounter_lb586a8* page_counter;  // 0x2b8
    u8 pad_0x2c0[8];
    UnkGuiDisplayObject* page_bar;  // 0x2c8
    f32 page_step;                  // 0x2d0
    u8 pad_0x2d4[0x2f8 - 0x2d4];
    UnkLogRef_lb586a8* next_arrow;  // 0x2f8
    UnkLogRef_lb586a8* prev_arrow;  // 0x300
    void* callback_set;             // 0x308

    UnkLogRecord_lb586a8* Record(u32 index) { return &records[index]; }
};
static_assert(__builtin_offsetof(UnkLog_lb586a8, callback_set) == 0x308, "layout");

// The text of a page, built out of line.
struct UnkLogText_lb586a8 {
    u8 data[0x20];

    explicit UnkLogText_lb586a8(const char* str) { fn_7100066b38(reinterpret_cast<UnkWideStr_0x20*>(this), str); }
    ~UnkLogText_lb586a8() { fn_7100066e44(this); }

    const UnkDialogText* Text() const { return reinterpret_cast<const UnkDialogText*>(this); }
};

static inline UnkGuiDisplayObject* Get(UnkLogRef_lb586a8* ref) {
    return ref ? ref->target : nullptr;
}

// Display object vtable slot 0x1e8: sends an event by name.
static inline void SendEvent(UnkGuiDisplayObject* object, const char* name, bool flag) {
    reinterpret_cast<void (***)(UnkGuiDisplayObject*, const char*, bool)>(object)[0][0x1e8 / 8](object, name, flag);
}

// Hands the event to a slot of the list's vtable.
static inline void PassEvent(UnkGuiDisplayObject* list, u32 slot, UnkLogEvent_lb586a8* event) {
    reinterpret_cast<void (***)(UnkGuiDisplayObject*, UnkLogEvent_lb586a8*)>(list)[0][slot / 8](list, event);
}

static inline void ShowArrow(UnkLogRef_lb586a8* const& arrow) {
    fn_71011cdc30(Get(arrow), true);
    SendEvent(Get(arrow), "ContinueArrowLoop", false);
}

static inline void SetArrow(UnkLogRef_lb586a8* const& arrow, bool show) {
    UnkGuiDisplayObject* object = Get(arrow);
    if (show) {
        fn_71011cdc30(object, true);
        SendEvent(Get(arrow), "ContinueArrowLoop", false);
    } else {
        fn_71011cdc30(object, false);
    }
}

// Whether the id's text contains `part` (never for the empty id).
static inline bool Contains(const CStrId& id, const char* part) {
    ++id.data->reads;
    return id.data != &g_string_pool->empty && CRntString_Contains(&id.data->string, part);
}

static inline void SetSpeaker(UnkMissionLogTarget_ovb0079* dialog, const CStrId& name) {
    fn_7100b01c08(dialog, reinterpret_cast<const UnkDlgId_ovb0069*>(&name));
}


// Registers the slot with the dialog's callback set.
static inline void Connect(void** slot, UnkMissionLogTarget_ovb0079* dialog) {
    if (*slot) {
        fn_71004567dc(*slot, slot);
        *slot = nullptr;
    }
    void* set = dialog->field_0x268;
    *slot = set;
    fn_7100a58e80(set, slot);
}

// Lets the log's input through again.
static inline void FinishSwitch(UnkLog_lb586a8* self) {
    self->vf_0x60();
    fn_710002fd10(&g_unk_717271e8f8->field_0xca8, reinterpret_cast<CStrId*>(&g_unk_7172765008[0]));
    self->delay = 0.12f;
}

static inline void ShowTutorials(UnkLog_lb586a8* self) {
    fn_7100fc9d78(g_unk_717275c380, &g_unk_71729f0178, self->tutorials);
    fn_71011cdc30(self->events->Object(), false);
    SendEvent(self, "TutorialsSelected", false);
    fn_71011cdc30(self->tutorials->Object(), true);
    fn_71011cf2a4(self->tutorials->Object(), true);
    fn_71011b6bbc(g_unk_717271e8f8, self->tutorials->Object(), false);
    self->page_step = self->page_counter->length / self->tutorials->count;
    s32 page = self->tutorials->page;
    fn_71011cca3c(self->page_bar, self->page_step * page);
    if (page >= 1)
        ShowArrow(self->prev_arrow);
    if (page < self->tutorials->count)
        ShowArrow(self->next_arrow);
    FinishSwitch(self);
}

static inline void ShowEvents(UnkLog_lb586a8* self) {
    fn_7100fc9d78(g_unk_717275c380, &g_unk_71729f0178, self->events);
    fn_71011cdc30(self->tutorials->Object(), false);
    SendEvent(self, "EventsSelected", false);
    fn_71011cdc30(self->events->Object(), true);
    fn_71011cf2a4(self->events->Object(), true);
    fn_71011b6bbc(g_unk_717271e8f8, self->events->Object(), false);
    s32 last = self->events->count - 1;
    self->page_step = self->page_counter->length / last;
    s32 page = self->events->page;
    fn_71011cca3c(self->page_bar, self->page_step * page);
    if (page >= 1)
        ShowArrow(self->prev_arrow);
    if (page + 1 < self->events->count)
        ShowArrow(self->next_arrow);
    FinishSwitch(self);
}

void fn_7100b586a8(UnkLog_lb586a8* self, UnkLogEvent_lb586a8* event) {
    fn_71011cf39c(reinterpret_cast<UnkChangeMenuStateButton_b48a3*>(self),
                  reinterpret_cast<UnkGuiEvent_b48a3*>(event));
    const bool events_shown = self->events->shown;
    if (events_shown && event->kind == 0x11) {
        // The list shows the newest record first; only those of kind 1 have pages.
        if (!self->record && self->record_count != 0 && self->events->page >= 0) {
            self->record = self->Record(self->record_count - 1 - self->events->page);
            if (self->record->kind != 1) {
                self->record = nullptr;
                event->handled = true;
                return;
            }
        }
        UnkMissionLogTarget_ovb0079* dialog = self->dialog;
        if (dialog && self->record) {
            const s32 last = self->record->count - 1;
            if (self->page > last) {
                self->page = 0;
                self->record = nullptr;
                Connect(&self->callback_set, dialog);
            } else {
                if (self->page < last)
                    dialog->field_0x260 = g_unk_7172765060;
                else
                    dialog->field_0x260 = g_unk_7172765068;

                CStrId id(self->record->Page(self->page));
                if (self->page == 0) {
                    fn_7100b021fc(reinterpret_cast<UnkGuiFocusUser318*>(self->dialog));
                    if (Contains(id, "ADAM"))
                        SetSpeaker(self->dialog, g_unk_7172765070);
                    else if (Contains(id, "PROFESSOR"))
                        SetSpeaker(self->dialog, g_unk_7172765078);
                    fn_7100b01e60(self->dialog, UnkLogText_lb586a8(id.Text()).Text(), g_unk_7172765080, CStrId::Empty(),
                                  Callback(self, fn_7100b5cec0), CStrId::Empty(),
                                  Callback(self, fn_7100b5cf1c));
                } else {
                    if (Contains(id, "ADAM")) {
                        SetSpeaker(self->dialog, g_unk_7172765070);
                    } else if (Contains(id, "PROFESSOR")) {
                        if (id == g_unk_7172765088[0] || id == g_unk_7172765088[1])
                            SetSpeaker(self->dialog, g_unk_7172765098);
                        else
                            SetSpeaker(self->dialog, g_unk_7172765078);
                    }
                    fn_7100b01e60(self->dialog, UnkLogText_lb586a8(id.Text()).Text(), g_unk_71727650a0, CStrId::Empty(),
                                  Callback(self, fn_7100b5cec0), CStrId::Empty(),
                                  Callback(self, fn_7100b5cf1c));
                }
                ++self->page;
            }
        }
        event->handled = true;
        return;
    }
    if (events_shown && event->kind == 0x15) {
        ShowTutorials(self);
        event->handled = true;
        return;
    }
    if (!events_shown && event->kind == 0x16) {
        ShowEvents(self);
        event->handled = true;
        return;
    }
    bool moved = false;
    if (event->kind == 8 || event->kind == 0x10) {
        if (events_shown)
            PassEvent(self->events->Object(), 0xb8, event);
        else
            PassEvent(self->tutorials->Object(), 0x158, event);
        moved = true;
    }
    if (event->kind == 7 || event->kind == 0xf) {
        if (events_shown)
            PassEvent(self->events->Object(), 0xb8, event);
        else
            PassEvent(self->tutorials->Object(), 0x150, event);
        moved = true;
    }
    if (!self->page_counter->shown || !moved)
        return;
    s32 page;
    if (events_shown) {
        page = self->events->page;
        SetArrow(self->next_arrow, page + 1 != self->events->count);
    } else {
        page = self->tutorials->page;
        SetArrow(self->next_arrow, page != self->tutorials->count);
    }
    SetArrow(self->prev_arrow, page >= 1);
    fn_71011cca3c(self->page_bar, self->page_step * page);
    fn_7100fc9d78(g_unk_717275c380, reinterpret_cast<UnkStateKey*>(&g_unk_71729f0298), self);
    event->handled = true;
}
