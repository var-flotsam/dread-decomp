// GUI::CBossRushReport's list, in GUI::CChangeMenuStateButton's unit (tools/tu_map.py unit 1654): fills the boss
// practice list with one button for each level reached in the boss rush or dread rush record, each with its number,
// boss name, best time and picture, then sizes the list's page and scroll bar.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_aca57c/UnkBufferString.h"
#include "../../../game_s7/UnkGuiS7.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "base/global/timeline/UnkWideStr_0x20.h"
#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBossAIComponent.h"
#include "game/GUI/CLabel.h"
#include "game/GUI/CList.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkGuiSprite.h"
#include "game/UnkHms.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU58.h"
#include "types.h"

using base::global::CStrId;

extern "C" int sprintf(char* buf, const char* fmt, ...);

struct UnkWeakTarget;
struct UnkButtonScreen_ovb0108;
UnkGuiDisplayObject* fn_7100af59bc(UnkButtonScreen_ovb0108* self);  // Adds a button to the list.
const CStrId& fn_7100af550c(s32 level);                             // The picture of a level's boss.

// The name hashes of a level button's children.
static const u64 kNumberLabel = 0xddd09e3d6b488a5c;
static const u64 kNameLabel = 0x171879eb226445a8;
static const u64 kTimeLabel = 0xe5069010dec17b68;
static const u64 kPicture = 0xdb72222dbce61335;

// What a button calls when it is activated.
struct UnkBossRushCallback_lb4b26c {
    void* object;
    void (*function)(char*);

    UnkBossRushCallback_lb4b26c(void* object, void (*function)(char*)) : object(object), function(function) {}
    UnkBossRushCallback_lb4b26c(const UnkBossRushCallback_lb4b26c& other)
        : object(other.object), function(other.function) {}
};

struct UnkLevelButton_laf5bcc : UnkGuiDisplayObject {
    u8 pad_0x198[0x290 - 0x198];
    void* activated_callback_context;           // 0x290
    void (*activated_callback)(char* context);  // 0x298

    void SetActivatedCallback(void* context, void (*callback)(char*)) {
        activated_callback_context = context;
        activated_callback = callback;
    }
};
static_assert(__builtin_offsetof(UnkLevelButton_laf5bcc, activated_callback_context) == 0x290, "layout");

struct UnkLevelList_laf5bcc {
    void** vtable;
    u8 pad_0x8[0x90 - 0x8];
    f32 height;  // 0x90
    u8 pad_0x94[0x1c8 - 0x94];
    s32 count;  // 0x1c8
    u8 pad_0x1cc[0x230 - 0x1cc];
    f32 width_margin;  // 0x230
    f32 item_spacing;  // 0x234
    s32 page_size;     // 0x238

    void SetSpacing(f32 margin, f32 spacing) {
        width_margin = margin;
        item_spacing = spacing;
    }
    void vf_0x230() { reinterpret_cast<void (*)(UnkLevelList_laf5bcc*)>(vtable[0x230 / 8])(this); }
    void vf_0x248() { reinterpret_cast<void (*)(UnkLevelList_laf5bcc*)>(vtable[0x248 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkLevelList_laf5bcc, page_size) == 0x238, "layout");

struct UnkLevelWidget_laf5bcc {
    u8 pad_0x0[0x90];
    f32 height;  // 0x90
};

struct UnkBossRushReport_laf5bcc {
    void** vtable;
    u8 pad_0x8[0x230 - 0x8];
    bool field_0x230;
    u8 pad_0x231[0x238 - 0x231];
    void* button_callback_context;           // 0x238
    void (*button_callback)(char* context);  // 0x240
    bool scroll_update_pending;              // 0x248
    u8 pad_0x249[0x24c - 0x249];
    f32 scroll_step;                          // 0x24c
    UnkLevelList_laf5bcc* list;               // 0x250
    UnkLevelWidget_laf5bcc* button_template;  // 0x258
    UnkGuiDisplayObject* scroll_bar;          // 0x260
    UnkLevelWidget_laf5bcc* scroll_bar_track; // 0x268
    u8 pad_0x270[0x278 - 0x270];
    UnkGuiDisplayObject* continue_down_label;  // 0x278
    UnkGuiDisplayObject* continue_up_label;    // 0x280

    void SetButtonCallback(void* context, void (*callback)(char*)) {
        button_callback = callback;
        button_callback_context = context;
    }
    void vf_0x58(f32 time) {
        reinterpret_cast<void (*)(UnkBossRushReport_laf5bcc*, f32)>(vtable[0x58 / 8])(this, time);
    }
};
static_assert(__builtin_offsetof(UnkBossRushReport_laf5bcc, button_callback) == 0x240, "layout");
static_assert(__builtin_offsetof(UnkBossRushReport_laf5bcc, continue_up_label) == 0x280, "layout");

using UnkLevelTimes = base::global::CRntSmallDictionary<u32, f32>;

// A CBossRushManager::SRushRecord.
struct UnkRushRecord_laf5bcc {
    UnkLevelTimes times;             // 0x0
    UnkLevelTimes best_times;        // 0x28
    UnkLevelTimes best_split_times;  // 0x50
    UnkLevelTimes best_level_times;  // 0x78
    s32 field_0xa0;
    s32 last_level;  // 0xa4: the furthest level reached

    // The furthest level reached; for a record that does not say, the furthest with a time.
    s32 LastLevel() const {
        if (last_level > 0)
            return last_level;
        s32 last = 0;
        for (const u32* key = best_split_times.keys; key != best_split_times.keys + best_split_times.count; ++key)
            last = (s32)*key > last ? (s32)*key : last;
        return last;
    }
};
static_assert(sizeof(UnkRushRecord_laf5bcc) == 0xa8, "layout");

struct UnkRush_laf5bcc {
    u8 pad_0x0[0xa68];
    UnkRushRecord_laf5bcc boss_rush_record;   // 0xa68
    UnkRushRecord_laf5bcc dread_rush_record;  // 0xb10

    UnkRushRecord_laf5bcc* BossRushRecord() { return &boss_rush_record; }
    UnkRushRecord_laf5bcc* DreadRushRecord() { return &dread_rush_record; }
};

static const u32 kLevelCount = 12;

static inline UnkRush_laf5bcc* GetRush() { return reinterpret_cast<UnkRush_laf5bcc*>(g_unk_71726bc570); }

struct UnkMainMenu_laf5bcc {
    u8 pad_0x0[0x3f0];
    s32 mode;  // 0x3f0: 2 for the dread rush
};

// A label's text built from a narrow string.
struct UnkTimeText_laf5bcc : UnkGuiText {
    explicit UnkTimeText_laf5bcc(const char* str) { fn_7100066b38(reinterpret_cast<UnkWideStr_0x20*>(this), str); }
    ~UnkTimeText_laf5bcc() { fn_7100066e44(this); }
};

// A signed number of seconds as "[-]HH:MM:SS".
static inline UnkTimeText_laf5bcc FormatTime(s32 seconds) {
    UnkHms hms;
    char buf[0x80];
    s32 v = seconds < 359999 ? seconds : 359999;
    v = v > -359999 ? v : -359999;
    const char* sign = g_empty_text;
    fn_7100081040(v < 0 ? -v : v, &hms);
    if (v < 0)
        sign = "-";
    sprintf(buf, "%s%02u:%02u:%02u", sign, hms.hours, hms.minutes, hms.seconds);
    return UnkTimeText_laf5bcc(buf);
}

// Whether the main menu shows the dread rush.
static inline bool IsDreadRush() {
    base::reflection::ReflectedObject* menu = fn_7100e033a8(g_unk_7101d47310);
    return menu && fn_710009d50c(menu->refl_GetDynamicClass(), fn_7100b34230()) &&
           reinterpret_cast<UnkMainMenu_laf5bcc*>(menu)->mode == 2;
}

// The button's child with this name hash when it is of the class `get_class` returns, else null.
static inline UnkGuiDisplayObject* FindPart(UnkGuiDisplayObject* button, u64 id,
                                            const base::reflection::CClass* (*get_class)()) {
    UnkGuiDisplayObject* child = fn_71011d98ec(static_cast<UnkGuiDisplayObjectContainer*>(button), id);
    return child && fn_710009d50c(child->GetClass(), get_class()) ? child : nullptr;
}

void fn_7100af5bcc(UnkWeakTarget* target, UnkBossRushCallback_lb4b26c callback) {
    auto* self = reinterpret_cast<UnkBossRushReport_laf5bcc*>(target);
    self->field_0x230 = true;
    self->SetButtonCallback(callback.object, callback.function);
    self->list->vf_0x248();
    self->list->SetSpacing(g_unk_7101647780.x, g_unk_7101647780.y);
    UnkBufferString<0x80, g_unk_7101a1b750> name("BossPracticeSlot");

    UnkRushRecord_laf5bcc* record = IsDreadRush() ? GetRush()->DreadRushRecord() : GetRush()->BossRushRecord();
    s32 last = record->LastLevel();
    s32 count = last + ((u32)last < kLevelCount ? 1 : 0);  // the next level can be practiced too

    for (s32 level = 1; level <= count; ++level) {
        auto* button = static_cast<UnkLevelButton_laf5bcc*>(
            fn_7100af59bc(reinterpret_cast<UnkButtonScreen_ovb0108*>(self)));
        if (!button)
            continue;
        if (UnkGuiDisplayObject* number = FindPart(button, kNumberLabel, fn_71011e8dfc))
            unk_gui::fn_71011ed0f0(number, level);
        if (UnkGuiDisplayObject* boss = FindPart(button, kNameLabel, fn_71011e8dfc))
            fn_71011ecfbc(static_cast<UnkGuiLabel*>(boss),
                          reinterpret_cast<const char32_t*>(&unk_gui::fn_7100af4650(level, true)));
        if (UnkGuiDisplayObject* time = FindPart(button, kTimeLabel, fn_71011e8dfc)) {
            const f32* best = record->best_level_times.Find(level);
            if (best != record->best_level_times.End())
                fn_71011ec468(static_cast<UnkGuiLabel*>(time), FormatTime((s32)*best), false);
            else
                fn_71011ec468(static_cast<UnkGuiLabel*>(time), UnkTimeText_laf5bcc("--:--:--"), false);
        }
        if (UnkGuiDisplayObject* picture = FindPart(button, kPicture, fn_71011f6890))
            fn_71011f8bdc(static_cast<UnkGuiSprite*>(picture), fn_7100af550c(level));
        button->SetActivatedCallback(self->button_callback_context, self->button_callback);
    }

    s32 page_size = (s32)(self->list->height / self->button_template->height);
    self->list->page_size = page_size;
    self->list->vf_0x230();
    fn_71012004ac(reinterpret_cast<UnkList_ovb0059*>(self->list));
    fn_7101201558(reinterpret_cast<char*>(self->list), 0);
    self->scroll_update_pending = self->list->count > page_size;
    fn_71011cdc30(self->scroll_bar, self->scroll_update_pending);
    fn_71011cdc30(self->continue_up_label, self->scroll_update_pending);
    fn_71011cdc30(self->continue_down_label, self->scroll_update_pending);
    s32 steps = self->list->count - 1;
    self->scroll_step = self->scroll_bar_track->height / (f32)steps;
    self->vf_0x58(0.0f);
}
