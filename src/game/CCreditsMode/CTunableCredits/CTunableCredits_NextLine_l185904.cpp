// CCreditsMode::CTunableCredits's unit (tools/tu_map.py unit 2724): puts the next credits text in a line that is
// off the screen, below the last line, with the style its text or its kind asks for; once the texts have run out
// it hides the last line.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s7/UnkGuiS7.h"
#include "base/math/IsNear.h"
#include "game/CBossAIComponent.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiFrames.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkLanguageText.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2733.h"
#include "game/UnkTU2755.h"
#include "types.h"

struct UnkLayoutText;
struct UnkCreditsLine;
struct UnkCreditsStyle;
struct UnkWideStr_7100067460;

struct UnkGuiFrame {
    u8 pad_0x0[0x8];
    s32 key;
    u8 pad_0xc[0x18];
    f32 field_0x24;
    f32 field_0x28;
    f32 field_0x2c;
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;
    f32 field_0x3c;
    f32 field_0x40;
    u8 pad_0x44[0x4];
};
static_assert(sizeof(UnkGuiFrame) == 0x48, "UnkGuiFrame layout");

// A credits text of the language singleton: the text and three flags.
struct UnkCreditsText_l185904 {
    u64 field_0x0;
    const wchar_t* data;
    u8 pad_0x10[0x10];
    bool blank;     // 0x20
    bool title;     // 0x21
    bool subtitle;  // 0x22
};

struct UnkLanguage_l185904 {
    u8 pad_0x0[0x60];
    UnkCreditsText_l185904* texts[1024];
};

// A line's style: its x position, font, the gap above it, the height it stops at (-1 for none) and alignment.
struct UnkCreditsStyle_l185904 {
    f32 x;
    const char* font;
    s32 gap;
    f32 delay;
    s32 align;
};
static_assert(sizeof(UnkCreditsStyle_l185904) == 0x20, "placeholder layout");

// The style of a text that has its own.
struct UnkCreditsNamedStyle_l185904 {
    const wchar_t* text;
    UnkCreditsStyle_l185904 style;
};

struct UnkCreditsLine_l185904 {
    UnkGuiDisplayObject* text;
    UnkGuiDisplayObject* shadow;
    u32 kind;
};

struct UnkCreditsNode_l185904 {
    UnkCreditsLine_l185904* line;
    UnkCreditsNode_l185904* next;
};

struct UnkCreditsMode_l185904 {
    u8 pad_0x0[0xa0];
    UnkCreditsNode_l185904* lines;  // 0xa0
    u8 pad_0xa8[0x18];
    s32 next_text;                 // 0xc0
    UnkCreditsLine_l185904* last;  // 0xc8
};
static_assert(__builtin_offsetof(UnkCreditsMode_l185904, last) == 0xc8, "placeholder layout");

struct UnkCreditsRgb_ovb0070 {
    f32 r, g, b;
    // Copied component by component.
    void Set(const UnkCreditsRgb_ovb0070& o) {
        r = o.r;
        g = o.g;
        b = o.b;
    }
};

struct UnkCreditsColor_ovb0070 {
    UnkCreditsRgb_ovb0070 rgb;
    f32 a;
    UnkCreditsColor_ovb0070(UnkCreditsRgb_ovb0070 rgb_, f32 a_) : rgb(rgb_), a(a_) {}
    UnkCreditsColor_ovb0070(f32 r, f32 g, f32 b, f32 a_) : rgb{r, g, b}, a(a_) {}
};

#define HIDDEN __attribute__((visibility("hidden")))
extern const s32 g_unk_7101647918[] HIDDEN;  // the screen's height in pixels, by resolution
extern const f32 g_unk_710164d0c8[] HIDDEN;  // each kind's x position
extern const s32 g_unk_710164d0d4[] HIDDEN;  // each kind's gap above it
__attribute__((visibility("hidden"))) extern const UnkCreditsStyle g_unk_7101cb4e60;  // the default style
extern const UnkCreditsNamedStyle_l185904 g_unk_7101cb4e80[3] HIDDEN;
extern const char* const g_unk_7101cb4fc8[] HIDDEN;  // each kind's font
// The tunable colours by line kind.
extern UnkCreditsRgb_ovb0070* g_unk_7101cb4fb0[] __attribute__((visibility("hidden")));

extern "C" int wcscmp(const wchar_t* a, const wchar_t* b);
bool fn_7100067460(const UnkWideStr_7100067460* self, const char32_t* str);
// `pos` moved by whole pixels of the frame `key` names.
UnkLabelVec2 fn_7101183ab0(UnkLabelVec2 pos, s32 dx, s32 dy, s32 key);
void fn_7101183d44(UnkCreditsLine* self, const UnkLayoutText* text, u32 index, const UnkCreditsLine* prev,
                   const UnkCreditsStyle* style, f32 y);

static inline UnkLanguage_l185904* Language() {
    UnkLanguage* language = g_unk_7101d47358;
    if (!language) {
        language = static_cast<UnkLanguage*>(AllocateObject(0x2068, 0x3f));
        fn_710119c020(language);
        g_unk_7101d47358 = language;
    }
    return reinterpret_cast<UnkLanguage_l185904*>(language);
}

static inline u32 ResolutionIndex() {
    UnkGuiFrame* frame = fn_71011b7a4c(g_unk_717271e8f8, 2);
    if (!frame || IsNear(frame->field_0x30, 1.0f / 720.0f))
        return 0;
    return IsNear(frame->field_0x30, 1.33f);
}

// The first line that shows nothing or has left the screen, or null.
static inline UnkCreditsLine_l185904* FindFreeLine(UnkCreditsNode_l185904* node) {
    for (; node; node = node->next) {
        if (!node->line->text)
            return node->line;
        if (!(fn_71011f6240(&node->line->text->field_0x78, 0, 0).y > -1.0f))
            return node->line;
    }
    return nullptr;
}

static inline const UnkCreditsStyle_l185904* FindNamedStyle(const wchar_t* text) {
    const UnkCreditsStyle_l185904* style = nullptr;
    u32 i = 0;
    s32 difference;
    do {
        difference = wcscmp(text, g_unk_7101cb4e80[i].text);
        if (difference == 0)
            style = &g_unk_7101cb4e80[i].style;
        ++i;
    } while (i < 3 && difference != 0);
    return style;
}

static inline void SetColor(UnkGuiDisplayObject* object, const UnkCreditsColor_ovb0070& color) {
    unk_gui::fn_71011cfc24(reinterpret_cast<unk_gui::UnkGuiObj*>(object),
                           reinterpret_cast<const unk_gui::UnkColor&>(color), 1);
}

// Colours the line's text by its kind, its shadow black.
static inline void ColorLine(const UnkCreditsLine_l185904* line) {
    if (!line->text)
        return;
    SetColor(line->text, UnkCreditsColor_ovb0070(*g_unk_7101cb4fb0[line->kind], 1.0f));
    if (line->shadow)
        SetColor(line->shadow, UnkCreditsColor_ovb0070(0.0f, 0.0f, 0.0f, 1.0f));
}

bool fn_7101185904(void* mode) {
    auto* self = static_cast<UnkCreditsMode_l185904*>(mode);
    UnkCreditsText_l185904* text = Language()->texts[self->next_text];
    if (!text) {
        if (self->last) {
            fn_71011cdc30(self->last->text, false);
            if (self->last->shadow)
                fn_71011cdc30(self->last->shadow, false);
        }
        return false;
    }
    UnkCreditsLine_l185904* line = FindFreeLine(self->lines);
    if (!line)
        return false;

    bool blank = text->blank;
    u32 kind = text->title ? 2 : text->subtitle;
    const wchar_t* chars = text->data ? text->data : reinterpret_cast<const wchar_t*>(g_unk_7101648434);
    UnkCreditsStyle_l185904 kind_style;
    const UnkCreditsStyle_l185904* style;
    if (blank) {
        style = reinterpret_cast<const UnkCreditsStyle_l185904*>(&g_unk_7101cb4e60);
    } else {
        style = FindNamedStyle(chars);
        if (!style) {
            kind_style.x = g_unk_710164d0c8[kind];
            const char32_t copyright[] = U"\u00a9";
            if (fn_7100067460(reinterpret_cast<const UnkWideStr_7100067460*>(text), copyright))
                kind_style.font = "digital_small";
            else
                kind_style.font = g_unk_7101cb4fc8[kind];
            kind_style.gap = 0;
            kind_style.delay = -1.0f;
            kind_style.align = 1;
            style = &kind_style;
        }
    }

    const UnkCreditsLine_l185904* last;
    f32 y;
    if (self->last) {
        f32 bottom = fn_71011f6240(&self->last->text->field_0x78, 0, 0).y + self->last->text->field_0x78.height;
        u32 resolution = ResolutionIndex();
        kind_style.gap = g_unk_710164d0d4[kind];
        y = fn_7101183ab0(UnkLabelVec2(0.0f, bottom), 0, style->gap * g_unk_7101647918[resolution], 2).y;
        last = self->last;
    } else {
        last = nullptr;
        y = 1.0f;
    }
    fn_7101183d44(reinterpret_cast<UnkCreditsLine*>(line), reinterpret_cast<const UnkLayoutText*>(text), kind,
                  reinterpret_cast<const UnkCreditsLine*>(last), reinterpret_cast<const UnkCreditsStyle*>(style), y);
    ColorLine(line);
    self->last = line;
    ++self->next_text;
    return true;
}
