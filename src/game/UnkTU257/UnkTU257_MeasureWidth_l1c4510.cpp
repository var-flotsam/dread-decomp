// UnkTU257: the width of a label's text in its font. A control character 1 to 9 escapes the next
// character (after 9 its code is a width of its own); colour tags "{c<digit>}" take no width.
// Names and layouts are placeholders.
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkFrameSource;
struct UnkLabelTextNode;

u32 fn_71001bd620(UnkFrameSource* self, u32 c);
void fn_71001bd548(UnkFrameSource* self, u32 frame, f32* out);

struct UnkTextBuffer_l1c4510 {
    void* vtable;
    const char32_t* data;  // 0x8
    u32 length;            // 0x10

    const char32_t* Data() const {
        return data ? data : reinterpret_cast<const char32_t*>(g_unk_7101648434);
    }
    u32 Length() const { return data ? length : 0; }
};

struct UnkTextNode_l1c4510 {
    u8 pad_0x0[0x80];
    UnkFrameSource* font;  // 0x80
    u8 pad_0x88[0x28];
    UnkTextBuffer_l1c4510 text;  // 0xb0
};
static_assert(__builtin_offsetof(UnkTextNode_l1c4510, text) == 0xb0, "layout");

// Whether a colour tag "{c<digit>}" (or "{C<digit>}") starts at `i`.
inline bool IsColorTag(const UnkTextBuffer_l1c4510& text, u32 i) {
    if (i + 4 > text.Length())
        return false;
    const char32_t* s = text.Data();
    return s[i] == U'{' && s[i + 3] == U'}' && s[i + 2] >= U'0' && s[i + 2] <= U'9' &&
           (s[i + 1] == U'c' || s[i + 1] == U'C');
}

u32 fn_71001c4510(UnkLabelTextNode* node) {
    const UnkTextNode_l1c4510* self = reinterpret_cast<const UnkTextNode_l1c4510*>(node);
    const char32_t* characters = self->text.Data();
    const u32 length = self->text.Length();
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
