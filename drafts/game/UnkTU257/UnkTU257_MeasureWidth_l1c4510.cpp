// Unit 257: the width of a UTF-32 text in a font. Control characters 1-9 escape the next character
// (after 9 its code is a width of its own), "{cN}" colour tags take no width.
// Names and layouts are placeholders.
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkFrameSource;
u32 fn_71001bd620(UnkFrameSource* self, u32 c);
void fn_71001bd548(UnkFrameSource* self, u32 frame, f32* out);

struct UnkTextBox257 {
    u8 pad_0x0[0x80];
    UnkFrameSource* font;  // 0x80
    u8 pad_0x88[0x30];
    const u32* text;  // 0xb8
    u32 length;       // 0xc0

    const u32* Text() const { return text ? text : g_unk_7101648434; }
    u32 Length() const {
        u32 n = length;
        return text ? n : 0;
    }

    bool IsColorTag(u32 i) const {
        if (i + 4 > Length())
            return false;
        const u32* s = Text();
        return s[i] == '{' && s[i + 3] == '}' && s[i + 2] - '0' <= 9 && (s[i + 1] | 0x20) == 'c';
    }
};

u32 fn_71001c4510(UnkTextBox257* self) {
    const u32* s = self->Text();
    if (self->text == nullptr)
        return 0;
    u32 n = self->length;
    if (n == 0)
        return 0;
    u32 total = 0;
    u32 escape = 0;
    for (u32 i = 0; i < n; i++) {
        f32 width = 0.0f;
        u32 c = s[i];
        if (escape == 0 && c - 1 < 9) {
            escape = c;
            continue;
        }
        if (self->IsColorTag(i)) {
            i += 3;
            continue;
        }
        if (escape != 9) {
            u32 glyph = fn_71001bd620(self->font, c);
            fn_71001bd548(self->font, glyph, &width);
            c = (u32)width;
        }
        total += c;
        escape = 0;
    }
    return total;
}
