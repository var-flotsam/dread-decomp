// Unit 2545 of tools/tu_map.py: the boss rush results panel shows the time difference (coloured by its
// sign, its title put before it in some languages) and three pairs of counts.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdio.h>

#include "base/UnkAtExit.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkHms.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2733.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU58.h"
#include "types.h"

using base::global::CStrId;

// As src/game/UnkAdamDialog.cpp declares it.
struct UnkDialogText {
    u8 unk_0x0[0x20];
    ~UnkDialogText() { fn_7100066e44(this); }
};

// As src/game/GUI/CLabel.cpp declares it: moves one text into another.
struct UnkLayoutText;

// Joins UTF-32 text and a text, and two texts.
UnkDialogText fn_71000670d0(const char32_t* left, const UnkDialogText& right);
UnkDialogText fn_71000670a0(const UnkDialogText& left, const UnkGuiText& right);

// U"{" in the read-only data.
__attribute__((visibility("hidden"))) extern const char32_t g_unk_7101648724[];

// A label text built from narrow or UTF-32 characters.
struct UnkText_ldd7ca8 {
    UnkGuiText text;
    explicit UnkText_ldd7ca8(const char* str) { fn_7100066b38(reinterpret_cast<UnkWideStr_0x20*>(this), str); }
    explicit UnkText_ldd7ca8(const char32_t* str) { fn_7100066a50(this, str); }
    ~UnkText_ldd7ca8() { fn_7100066e44(this); }
};

static inline void Assign(UnkDialogText& dst, const UnkDialogText& src) {
    fn_7100066d4c(reinterpret_cast<UnkLayoutText*>(&dst), reinterpret_cast<const UnkLayoutText*>(&src));
}

static inline const UnkGuiText& AsGuiText(const UnkDialogText& text) {
    return reinterpret_cast<const UnkGuiText&>(text);
}

static inline UnkLanguage* Language() {
    UnkLanguage* language = g_unk_7101d47358;
    if (!language) {
        language = static_cast<UnkLanguage*>(AllocateObject(0x2068, 0x3f));
        fn_710119c020(language);
        g_unk_7101d47358 = language;
    }
    return language;
}

struct UnkResultsPanel_ldd7ca8 {
    u8 pad_0x0[0xb0];
    u32 field_0xb0;
    u8 pad_0xb4[0xc];
    f32 field_0xc0;
    u8 pad_0xc4[4];
    f32 field_0xc8;
    u8 pad_0xcc[0x10];
    f32 field_0xdc;
    u8 pad_0xe0[0x1c];
    f32 field_0xfc;
    f32 field_0x100;
    f32 field_0x104;
    f32 field_0x108;
    f32 field_0x10c;
    f32 field_0x110;
    u8 pad_0x114[0x4c];
    UnkGuiDisplayObject* field_0x160;
    UnkGuiDisplayObject* field_0x168;
    UnkGuiDisplayObject* field_0x170;
    u8 pad_0x178[0x10];
    UnkGuiDisplayObject* field_0x188;
    UnkGuiDisplayObject* field_0x190;
};
static_assert(__builtin_offsetof(UnkResultsPanel_ldd7ca8, field_0x190) == 0x190, "layout");

// Hides the label, sets its text and shows it again.
static inline void SetLabel(UnkGuiDisplayObject*& label, const UnkGuiText& text) {
    fn_71011cdce8(label, false);
    fn_71011cdc30(label, false);
    fn_71011ec468(static_cast<UnkGuiLabel*>(label), text, false);
    fn_71011cdce8(label, true);
    fn_71011cdc30(label, true);
}

void fn_7100dd7ca8(UnkResultsPanel_ldd7ca8* self) {
    char buf[0x80];
    self->field_0xb0 = 0;
    s32 diff = (s32)(self->field_0xc8 + self->field_0xc0) - (s32)self->field_0xdc;
    u32 seconds = diff < 0 ? -diff : diff;
    if (seconds > 359999)
        seconds = 359999;
    UnkHms hms;
    fn_7100081040(seconds, &hms);
    if (diff > 0)
        sprintf(buf, "{c2} +%02u:%02u:%02u{c0}", hms.hours, hms.minutes, hms.seconds);
    else if (diff >= 0)
        sprintf(buf, "{c0} +%02u:%02u:%02u{c0}", hms.hours, hms.minutes, hms.seconds);
    else
        sprintf(buf, "{c4} -%02u:%02u:%02u{c0}", hms.hours, hms.minutes, hms.seconds);

    switch (fn_710119c9f4(Language())) {
    default: {
        // The title, an opening brace and the time on the title label, a closing brace on the time label.
        UnkText_ldd7ca8 time(buf);
        static const CStrId key("GUI_BOSSRUSH_LOADING_TIME_DIFFERENCE", true);
        UnkDialogText title = fn_710119d040(Language(), key);
        Assign(title, fn_71000670d0(g_unk_7101648724, title));
        Assign(title, fn_71000670a0(title, time.text));
        fn_71011ec468(static_cast<UnkGuiLabel*>(self->field_0x190), AsGuiText(title), false);
        fn_71011cdce8(self->field_0x190, true);
        fn_71011cdc30(self->field_0x190, true);
        fn_71011cdce8(self->field_0x188, false);
        fn_71011cdc30(self->field_0x188, false);
        fn_71011ec468(static_cast<UnkGuiLabel*>(self->field_0x188),
                      UnkText_ldd7ca8(reinterpret_cast<const char32_t*>(g_unk_7101648434)).text, false);
        fn_71011cdce8(self->field_0x188, true);
        fn_71011cdc30(self->field_0x188, true);
        break;
    }
    case 10:
    case 11:
    case 12:
    case 13:
    case 14: {
        // The title and the time on labels of their own.
        static const CStrId key("GUI_BOSSRUSH_LOADING_TIME_DIFFERENCE", true);
        UnkDialogText title = fn_710119d040(Language(), key);
        SetLabel(self->field_0x190, AsGuiText(title));
        UnkText_ldd7ca8 time(buf);
        SetLabel(self->field_0x188, time.text);
        break;
    }
    }

    sprintf(buf, "%.0f/%.0f", self->field_0xfc, self->field_0x100);
    {
        UnkText_ldd7ca8 text(buf);
        SetLabel(self->field_0x160, text.text);
        fn_71011cfba8(self->field_0x160, 0.0f);
    }
    sprintf(buf, "%.0f/%.0f", self->field_0x104, self->field_0x108);
    {
        UnkText_ldd7ca8 text(buf);
        SetLabel(self->field_0x168, text.text);
        fn_71011cfba8(self->field_0x168, 0.0f);
    }
    sprintf(buf, "%.0f/%.0f", self->field_0x10c, self->field_0x110);
    {
        UnkText_ldd7ca8 text(buf);
        SetLabel(self->field_0x170, text.text);
        fn_71011cfba8(self->field_0x170, 0.0f);
    }
}
