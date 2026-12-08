// CTunableCredits' unit (tools/tu_map.py unit 2724): sets up one credits line from its style (font, position,
// text, alignment) and places it after the previous line when both share a delay. Names and layouts are
// placeholders.
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "base/math/CVector.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU2755.h"
#include "types.h"

struct UnkLayoutText;
void fn_7100066d4c(UnkLayoutText* self, const UnkLayoutText* other);
void fn_71011eec50(UnkGuiDisplayObject* label, f32 scale);

// A credits line's style: its x position, font, delay and alignment.
struct UnkCreditsStyle {
    f32 x;
    u8 pad_0x4[0x4];
    const char* font;
    u8 pad_0x10[0x4];
    f32 delay;
    s32 align;
};

__attribute__((visibility("hidden"))) extern const UnkCreditsStyle g_unk_7101cb4e60;  // the default style

struct UnkCreditsLine {
    UnkGuiDisplayObject* label;
    u8 pad_0x8[0x8];
    u32 index;
    u8 pad_0x14[0x4];
    f32 delay;
    f32 offset;
    bool is_default;
    u8 pad_0x21[0x7];
    UnkGuiText text;
};

// The label's text, from UTF-32 characters or copied from another text.
struct UnkCreditsText : UnkGuiText {
    explicit UnkCreditsText(const char32_t* chars) { fn_7100066a50(this, chars); }
    explicit UnkCreditsText(const UnkLayoutText* other) { fn_7100066cac(this, other); }
    ~UnkCreditsText() { fn_7100066e44(this); }
};

void fn_7101183d44(UnkCreditsLine* self, const UnkLayoutText* text, u32 index, const UnkCreditsLine* prev,
                   const UnkCreditsStyle* style, f32 y) {
    bool is_default = style == &g_unk_7101cb4e60;
    if (UnkGuiDisplayObject* label = self->label) {
        base::math::CVector2D pos;
        pos.x = style->x;
        pos.y = y;
        {
            base::global::CStrId font(style->font, true);
            CLabel_SetFont(label, font);
        }
        fn_71011ed018(self->label, 0);
        fn_71011cde64(self->label, &pos, 2, 0);
        bool has_text = style != &g_unk_7101cb4e60;
        fn_71011ec468(self->label,
                      has_text ? UnkCreditsText(text)
                               : UnkCreditsText(reinterpret_cast<const char32_t*>(g_unk_7101648434)),
                      false);
        fn_71011cdc30(self->label, has_text);
        fn_71011d0088(self->label, true);
        fn_71011eec50(self->label, 0.5f);
        fn_71011cd5a0(self->label);
        if (style->align == 1) {
            pos.x += self->label->field_0x78.width * -0.5f;
            fn_71011cde64(self->label, &pos, 2, 0);
            fn_71011cd5a0(self->label);
        }
    }
    self->is_default = is_default;
    f32 delay = style->delay;
    delay = delay == -1.0f || delay > 0.0f ? delay : -1.0f;  // a positive delay, or -1 for none
    self->delay = delay;
    f32 offset = delay;
    if (prev && delay != -1.0f && delay == prev->delay) {
        f32 prev_offset = prev->offset;
        f32 prev_y = fn_71011f6240(&prev->label->field_0x78, 0, 0).y;
        UnkGuiPos own = fn_71011f6240(&self->label->field_0x78, 0, 0);
        offset = prev_offset - (prev_y - own.y);
    }
    self->offset = offset;
    self->index = index;
    fn_7100066d4c(reinterpret_cast<UnkLayoutText*>(&self->text), text);
}
