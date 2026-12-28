// Unit 1691: shows the chosen rush on the boss rush screen: its record's title, its tip (or why it is locked),
// its best time or its survival record, and its widgets dimmed for what is not there yet.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_aca57c/UnkBufferString.h"
#include "../../game_s7/UnkGuiS7.h"
#include "base/global/CRntString.h"
#include "base/global/timeline/CEvent.h"
#include "base/global/timeline/UnkWideStr_0x20.h"
#include "game/CBossAIComponent.h"
#include "game/GUI/CLabel.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkTU1691.h"
#include "game/UnkTU2544.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU57.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using UnkText = UnkWideStr_0x20;  // the GUI's name for it (src/game_s7/UnkGuiS7.h)

UnkText fn_7100af45b0(s32 seconds, bool showPlus);
void fn_71011ceb54(UnkGuiDisplayObject* self, f32 value);
void fn_71011cebb0(UnkGuiDisplayObject* self, f32 value);
void fn_71011cec0c(UnkGuiDisplayObject* self, f32 value);

extern const unk_gui::UnkColor g_unk_710164b920 __attribute__((visibility("hidden")));  // an unlocked rush's
extern const unk_gui::UnkColor g_unk_7172763ff4 __attribute__((visibility("hidden")));  // a locked rush's

struct UnkTimes_lb4b4a8 {
    f32* data;
    u64 field_0x8;
    u32 count;

    f32 Last() const { return *(data + count - 1); }
};

// The rushes' records (what g_unk_71726bc570 points at).
struct UnkRush_lb4b4a8 {
    u8 pad_0x0[0xa90];
    UnkTimes_lb4b4a8 boss_times;  // 0xa90
    u8 pad_0xaa8[0x48];
    u32 boss_attempts;  // 0xaf0
    u8 pad_0xaf4[0x44];
    UnkTimes_lb4b4a8 dread_times;  // 0xb38
    u8 pad_0xb50[0x48];
    u32 dread_attempts;  // 0xb98
    u8 pad_0xb9c[0xc4];
    s32 survival_record;  // 0xc60: negative for none
};
static_assert(__builtin_offsetof(UnkRush_lb4b4a8, boss_attempts) == 0xaf0, "UnkRush_lb4b4a8 layout");
static_assert(__builtin_offsetof(UnkRush_lb4b4a8, dread_times) == 0xb38, "UnkRush_lb4b4a8 layout");
static_assert(__builtin_offsetof(UnkRush_lb4b4a8, dread_attempts) == 0xb98, "UnkRush_lb4b4a8 layout");
static_assert(__builtin_offsetof(UnkRush_lb4b4a8, survival_record) == 0xc60, "UnkRush_lb4b4a8 layout");

enum UnkRushMode_lb4b4a8 {
    RushMode_Boss = 0,
    RushMode_Survival = 1,
    RushMode_Dread = 2,
};

struct UnkBossRushScreen_lb4b4a8 {
    u8 pad_0x0[8];
    UnkGuiDisplayObject* root;  // 0x8
    u32 mode;                   // 0x10
    u8 pad_0x14[0x2c];
    UnkGuiDisplayObject* lock;           // 0x40
    UnkGuiDisplayObject* tip;            // 0x48
    UnkGuiDisplayObject* time_button;    // 0x50
    UnkGuiDisplayObject* record_button;  // 0x58
    UnkGuiDisplayObject* clear_button;   // 0x60
    UnkGuiDisplayObject* start_button;   // 0x68
    u8 pad_0x70[8];
    WeakHandle* title;  // 0x78
    WeakHandle* value;  // 0x80
    u8 pad_0x88[0x38];
    UnkGuiDisplayObject* picture;  // 0xc0
    UnkGuiDisplayObject* frame;    // 0xc8
    bool has_times;                // 0xd0
    bool has_record;               // 0xd1
    bool has_attempts;             // 0xd2
    bool unlocked;                 // 0xd3
};
static_assert(__builtin_offsetof(UnkBossRushScreen_lb4b4a8, lock) == 0x40, "UnkBossRushScreen_lb4b4a8 layout");
static_assert(__builtin_offsetof(UnkBossRushScreen_lb4b4a8, title) == 0x78, "UnkBossRushScreen_lb4b4a8 layout");
static_assert(__builtin_offsetof(UnkBossRushScreen_lb4b4a8, unlocked) == 0xd3, "UnkBossRushScreen_lb4b4a8 layout");

static inline UnkGuiDisplayObject* TargetOf(const WeakHandle* handle) {
    return reinterpret_cast<UnkGuiDisplayObject*>(handle ? handle->target : nullptr);
}

static inline UnkWideStr_0x20 MakeText(const char* str) {
    UnkWideStr_0x20 text;
    fn_7100066b38(&text, str);
    return text;
}

void fn_7100b4b4a8(char* object) {
    UnkBossRushScreen_lb4b4a8* self = reinterpret_cast<UnkBossRushScreen_lb4b4a8*>(object);
    UnkBufferString<0x80, g_unk_7101a1b750> title;
    UnkBufferString<0x80, g_unk_7101a1b750> tip;
    UnkRush_lb4b4a8* rush = reinterpret_cast<UnkRush_lb4b4a8*>(g_unk_71726bc570);
    s32 seconds = -1;
    s32 record = -1;
    bool shows_record = false;
    bool shows_time = false;
    self->has_record = false;
    self->has_attempts = false;

    switch (self->mode) {
    case RushMode_Boss:
        shows_time = fn_7100dc8b88(reinterpret_cast<UnkRush_b0195*>(rush));
        self->unlocked = shows_time;
        self->has_times = shows_time;
        CRntString_AssignCString(title.Str(), "#GUI_BOSSRUSH_BEST_TIME_BOSSRUSH_SCREEN");
        CRntString_AssignCString(tip.Str(), self->unlocked ? "#GUI_BOSSRUSH_TIP_BOSSRUSH"
                                                           : "#GUI_BOSSRUSH_BOSSRUSH_LOCKED_DESC");
        if (rush->boss_times.count != 0) {
            seconds = static_cast<s32>(rush->boss_times.Last());
            self->has_record = true;
        }
        if (rush->boss_attempts != 0)
            self->has_attempts = true;
        break;
    case RushMode_Dread:
        shows_time = fn_7100dc8c5c(reinterpret_cast<UnkRush_b0195*>(rush));
        self->unlocked = shows_time;
        self->has_times = shows_time;
        CRntString_AssignCString(title.Str(), "#GUI_BOSSRUSH_BEST_TIME_DREADRUSH_SCREEN");
        CRntString_AssignCString(tip.Str(), self->unlocked ? "#GUI_BOSSRUSH_TIP_DREADRUSH"
                                                           : "#GUI_BOSSRUSH_DREADRUSH_LOCKED_DESC");
        if (rush->dread_times.count != 0) {
            seconds = static_cast<s32>(rush->dread_times.Last());
            self->has_record = true;
        }
        if (rush->dread_attempts != 0)
            self->has_attempts = true;
        break;
    case RushMode_Survival:
        shows_record = fn_7100dc8d30(reinterpret_cast<UnkRush_b0195*>(rush));
        self->unlocked = shows_record;
        self->has_times = false;
        CRntString_AssignCString(title.Str(), "#GUI_BOSSRUSH_SURVIVAL_RECORD_SCREEN");
        CRntString_AssignCString(tip.Str(), self->unlocked ? "#GUI_BOSSRUSH_SURVIVAL_TIP"
                                                           : "#GUI_BOSSRUSH_SURVIVAL_LOCKED_DESC");
        record = rush->survival_record;
        self->has_record = record >= 0;
        break;
    }

    fn_71011cec68(self->time_button, self->has_times ? 1.0f : 0.35f);
    fn_71011ce208(self->time_button, 0.2f);
    fn_71011cec68(self->clear_button, self->has_record || self->has_attempts ? 1.0f : 0.35f);
    fn_71011ce208(self->clear_button, 0.2f);
    fn_71011cec68(self->record_button, self->has_record ? 1.0f : 0.35f);
    fn_71011ce208(self->record_button, 0.2f);
    fn_71011cec68(self->start_button, self->unlocked ? 1.0f : 0.35f);
    fn_71011ce208(self->start_button, 0.2f);
    fn_71011cec68(self->frame, self->unlocked ? 0.7843137f : 0.35f);
    fn_71011ce208(self->frame, 0.2f);
    fn_71011ceb54(self->picture, self->unlocked ? 1.0f : 0.6f);
    fn_71011cebb0(self->picture, self->unlocked ? 1.0f : 0.7f);
    fn_71011cec0c(self->picture, self->unlocked ? 1.0f : 0.7f);
    fn_71011ce208(self->picture, 0.2f);

    fn_71011ec424(TargetOf(self->title), *title.Str());
    unk_gui::fn_71011cfc24(reinterpret_cast<unk_gui::UnkGuiObj*>(TargetOf(self->title)),
                           self->unlocked ? g_unk_710164b920 : g_unk_7172763ff4, 1);
    fn_71011ec424(self->tip, *tip.Str());
    fn_71011cdc30(self->lock, !self->unlocked);
    fn_71011cdc30(TargetOf(self->value), shows_record | shows_time);
    if (shows_time) {
        UnkGuiLabel* label = static_cast<UnkGuiLabel*>(TargetOf(self->value));
        UnkWideStr_0x20 text = seconds < 0 ? MakeText("--:--:--") : fn_7100af45b0(seconds, false);
        fn_71011ec468(label, reinterpret_cast<const UnkGuiText&>(text), false);
        fn_7100066e44(&text);
    } else if (shows_record) {
        UnkBufferString<0x20, g_unk_7101a1b5a0> text("---");
        if (record >= 0) {
            CRntString_Assign(text.Str(), &g_empty_rnt_string);
            fn_710007f634(text.Str(), record);
        }
        fn_71011ec424(TargetOf(self->value), *text.Str());
    }
    fn_71011cd5a0(self->root);
}
