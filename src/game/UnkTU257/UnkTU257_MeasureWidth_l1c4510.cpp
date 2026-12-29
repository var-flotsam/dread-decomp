// UnkTU257: the width of a label's text in its font. A control character 1 to 9 escapes the next
// character (after 9 its code is a width of its own); colour tags "{c<digit>}" take no width.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU250.h"
#include "game/UnkTU2553.h"
#include "game/UnkTextNode257.h"
#include "types.h"

struct UnkLabelTextNode;

static inline const char32_t* Characters(const base::WideString* text) {
    return text->characters ? text->characters : reinterpret_cast<const char32_t*>(g_unk_7101648434);
}

static inline u32 Length(const base::WideString* text) { return text->characters ? text->length : 0; }

// Whether a colour tag "{c<digit>}" (or "{C<digit>}") starts at `i`.
static inline bool IsColorTag(const base::WideString& text, u32 i) {
    if (i + 4 > Length(&text))
        return false;
    const char32_t* s = Characters(&text);
    return s[i] == U'{' && s[i + 3] == U'}' && s[i + 2] >= U'0' && s[i + 2] <= U'9' &&
           (s[i + 1] == U'c' || s[i + 1] == U'C');
}

u32 fn_71001c4510(UnkLabelTextNode* node) {
    const UnkTextNode257* self = reinterpret_cast<const UnkTextNode257*>(node);
    const char32_t* characters = Characters(&self->text);
    const u32 length = Length(&self->text);
    u32 total = 0;
    u32 control = 0;  // the control character read last, until a character is measured
    for (u32 i = 0; i < length; ++i) {
        f32 width = 0.0f;
        const char32_t c = characters[i];
        if (control == 0 && c >= 1 && c <= 9) {
            control = c;
            continue;
        }
        if (IsColorTag(self->text, i)) {
            i += 3;
            continue;
        }
        u32 advance = c;
        if (control != 9) {
            const u32 glyph = fn_71001bd620(self->font, c);
            fn_71001bd548(self->font, glyph, &width);
            advance = static_cast<u32>(width);
        }
        total += advance;
        control = 0;
    }
    return total;
}
