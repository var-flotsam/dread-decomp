// Unit 2545: builds the results' rows, one for each time that counts towards the total: a label with the time
// ("+HH:MM:SS") and a caption beside it, both placed by the row's number and faded in later.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdio.h>

#include "base/global/timeline/CEvent.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkHms.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU58.h"
#include "types.h"

namespace unk_gui {
struct UnkGuiObj;
struct UnkColor;
void fn_71011cfc24(UnkGuiObj* object, const UnkColor& color, u32 value);
}  // namespace unk_gui

using base::math::CVector2D;

struct UnkColor_ldd6ba8 {
    f32 r, g, b, a;
};

extern const UnkColor_ldd6ba8 g_unk_7101aa9740 __attribute__((visibility("hidden")));  // a bonus row's
// The rows' captions.
extern const char32_t* g_unk_7101aa96d8;
extern const char32_t* g_unk_7101aa96e0;
extern const char32_t* g_unk_7101aa96e8;
extern const char32_t* g_unk_7101aa96f0;
extern const char32_t* g_unk_7101aa96f8;

struct UnkRow_ldd6ba8 {
    UnkGuiDisplayObject* label;    // the time
    UnkGuiDisplayObject* caption;  // 0x8
    u8 pad_0x10[0x10];
    f32 seconds;  // 0x20
    u8 pad_0x24[4];
};
static_assert(sizeof(UnkRow_ldd6ba8) == 0x28, "UnkRow_ldd6ba8 layout");

struct UnkResults_ldd6ba8 {
    u8 pad_0x0[0xb0];
    f32 time;  // 0xb0
    u8 pad_0xb4[4];
    f32 field_0xb8;  // no rows without it
    u8 pad_0xbc[4];
    f32 field_0xc0;
    u8 pad_0xc4[4];
    f32 field_0xc8;
    u8 pad_0xcc[8];
    f32 field_0xd4;
    u8 pad_0xd8[8];
    bool field_0xe0;
    u8 pad_0xe1[0x33];
    f32 field_0x114;
    f32 field_0x118;
    f32 field_0x11c;
    u8 pad_0x120[0x78];
    UnkRow_ldd6ba8 rows[5];  // 0x198
    a_u32 rowCount;          // 0x260: read again after a row's seconds are stored, so without alias info
};
static_assert(__builtin_offsetof(UnkResults_ldd6ba8, field_0xe0) == 0xe0, "UnkResults_ldd6ba8 layout");
static_assert(__builtin_offsetof(UnkResults_ldd6ba8, field_0x114) == 0x114, "UnkResults_ldd6ba8 layout");
static_assert(__builtin_offsetof(UnkResults_ldd6ba8, rows) == 0x198, "UnkResults_ldd6ba8 layout");
static_assert(__builtin_offsetof(UnkResults_ldd6ba8, rowCount) == 0x260, "UnkResults_ldd6ba8 layout");

struct UnkRowText_ldd6ba8 {
    UnkGuiText text;

    explicit UnkRowText_ldd6ba8(const char* str) { fn_7100066b38(reinterpret_cast<UnkWideStr_0x20*>(this), str); }
    explicit UnkRowText_ldd6ba8(const char32_t* str) { fn_7100066a50(this, str); }
    ~UnkRowText_ldd6ba8() { fn_7100066e44(this); }
};

static const u32 kMaxSeconds = 359999;  // 99:59:59

static inline void Show(UnkGuiDisplayObject* object, bool value) {
    fn_71011cdce8(object, value);
    fn_71011cdc30(object, value);
}

static inline void SplitSeconds(u32 seconds, UnkHms* hms) {
    fn_7100081040(seconds < kMaxSeconds ? seconds : kMaxSeconds, hms);
}

static inline void SetText(UnkGuiDisplayObject* label, const UnkRowText_ldd6ba8& text) {
    fn_71011ec468(static_cast<UnkGuiLabel*>(label), text.text, false);
}

static inline void SetPosition(UnkGuiDisplayObject* object, const CVector2D& position) {
    fn_71011cde64(object, &position, 1, 1);
}

static inline void SetColor(UnkGuiDisplayObject* object, const UnkColor_ldd6ba8& color) {
    unk_gui::fn_71011cfc24(reinterpret_cast<unk_gui::UnkGuiObj*>(object),
                           reinterpret_cast<const unk_gui::UnkColor&>(color), 1);
}

static const f32 kLabelX = 0.035f;
static const f32 kCaptionX = kLabelX + 0.13f;

static inline CVector2D GetRowPosition(const UnkResults_ldd6ba8* self, f32 x) {
    f32 y = self->rowCount * 0.05f - 0.18f + 0.07f;
    return {x, y};
}

// The next row's label, showing `text` in its place.
static inline UnkGuiDisplayObject* StartRow(UnkResults_ldd6ba8* self, const UnkRowText_ldd6ba8& text) {
    UnkGuiDisplayObject* label = self->rows[self->rowCount].label;
    Show(label, false);
    SetText(label, text);
    Show(label, true);
    SetPosition(label, GetRowPosition(self, kLabelX));
    return label;
}

// Sets the row's caption, which finishes it.
// CLEANUP(steering): inlining: each row has its own inlined copy of the finish (always_inline)
__attribute__((always_inline)) static inline void FinishRow(UnkResults_ldd6ba8* self,
                                                            const char32_t* const& text) {
    UnkGuiDisplayObject* caption = self->rows[self->rowCount].caption;
    Show(caption, false);
    SetText(caption, UnkRowText_ldd6ba8(text));
    Show(caption, true);
    SetPosition(caption, GetRowPosition(self, kCaptionX));
    Show(caption, true);
    fn_71011cfba8(caption, 0.0f);
    self->rowCount++;
}

// CLEANUP(steering): inlining: each row has its own inlined copy of the finish (always_inline)
void fn_7100dd6ba8(UnkResults_ldd6ba8* self) {
    self->time = 0.0f;
    self->rowCount = 0;
    if (self->field_0xb8 < 0.001f)
        return;

    if (!self->field_0xe0) {
        f32 seconds = self->field_0xc8 - self->field_0xd4;
        self->rows[self->rowCount].seconds = seconds;
        {
            UnkHms hms;
            SplitSeconds(static_cast<u32>(seconds), &hms);
            char buf[0x80];
            sprintf(buf, "+%02u:%02u:%02u", hms.hours, hms.minutes, hms.seconds);
            UnkRowText_ldd6ba8 text(buf);
            SetColor(StartRow(self, text), UnkColor_ldd6ba8{0.44787085f, 0.8433697f, 0.9075472f, 1.0f});
        }
        FinishRow(self, g_unk_7101aa96d8);
        if (self->field_0xc0 > 0.001f) {
            self->rows[self->rowCount].seconds = self->field_0xc0;
            {
                UnkHms hms;
                SplitSeconds(static_cast<u32>(self->rows[self->rowCount].seconds), &hms);
                char buf[0x80];
                sprintf(buf, "+%02u:%02u:%02u", hms.hours, hms.minutes, hms.seconds);
                UnkRowText_ldd6ba8 text(buf);
                SetColor(StartRow(self, text), UnkColor_ldd6ba8{1.0f, 0.0f, 0.0f, 1.0f});
            }
            FinishRow(self, g_unk_7101aa96e0);
        }
    } else {
        if (self->field_0x114 > 0.0f) {
            self->rows[self->rowCount].seconds = self->field_0x114;
            {
                UnkHms hms;
                SplitSeconds(static_cast<u32>(self->field_0x114), &hms);
                char buf[0x80];
                sprintf(buf, "+%02u:%02u:%02u", hms.hours, hms.minutes, hms.seconds);
                UnkRowText_ldd6ba8 text(buf);
                SetColor(StartRow(self, text), g_unk_7101aa9740);
            }
            FinishRow(self, g_unk_7101aa96e8);
        }
        if (self->field_0x118 > 0.0f) {
            self->rows[self->rowCount].seconds = self->field_0x118;
            {
                UnkHms hms;
                SplitSeconds(static_cast<u32>(self->field_0x118), &hms);
                char buf[0x80];
                sprintf(buf, "+%02u:%02u:%02u", hms.hours, hms.minutes, hms.seconds);
                UnkRowText_ldd6ba8 text(buf);
                SetColor(StartRow(self, text), g_unk_7101aa9740);
            }
            FinishRow(self, g_unk_7101aa96f0);
        }
    }
    if (self->field_0x11c > 0.0f) {
        self->rows[self->rowCount].seconds = self->field_0x11c;
        {
            UnkHms hms;
            SplitSeconds(static_cast<u32>(self->field_0x11c), &hms);
            char buf[0x80];
            sprintf(buf, "+%02u:%02u:%02u", hms.hours, hms.minutes, hms.seconds);
            UnkRowText_ldd6ba8 text(buf);
            SetColor(StartRow(self, text), g_unk_7101aa9740);
        }
        FinishRow(self, g_unk_7101aa96f8);
    }
}
