// build-flags: debug-info
// Unit 257: lays out the glyphs of a UTF-32 text in a glyph batch: metrics from the font scaled by the
// text scale, "{cN}" tags change the tint, control characters 1-9 escape the next character.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "game/UnkTU250.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU53.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector4D;

struct UnkFrameSource;
struct UnkPos2_A1b71;
struct UnkUnit250Shorts_b65a1;
struct UnkUnit250_A1b71;
struct UnkWordPair_A1b71;
struct UnkGlyphWords257 {
    u32 a;
    u32 b;
};

f32 fn_71001bd628(UnkFrameSource* self);
f32 fn_71001bd59c(UnkUnit250Shorts_b65a1* self);
f32 fn_71001bd634(UnkUnit250Shorts_b65a1* self);
f32 fn_71001bd644(UnkUnit250Shorts_b65a1* self);
void fn_71001bd4e8(UnkFrameSource* self, u32 frame, CVector2D* out);
void fn_71001bd5a8(UnkFrameSource* self, u32 frame, CVector2D* out);
void fn_71001bd454(UnkUnit250_A1b71* self, u32 i, UnkWordPair_A1b71* pair, UnkPos2_A1b71* pos);

__attribute__((visibility("hidden"))) extern const f32 g_unk_7101648a94[];
__attribute__((visibility("hidden"))) extern const f32 g_unk_7101648ab0[];
__attribute__((visibility("hidden"))) extern const f32 g_unk_7101648acc[];

struct UnkGlyphBatch257 {
    u8 pad_0x0[0x4c];
    f32 field_0x4c;
    f32 field_0x50;
    f32 field_0x54;
    f32 field_0x58;
    u8 pad_0x5c[0x151];
    bool dirty;  // 0x1ad

    void Set4c(f32 v) {
        field_0x4c = v;
        dirty = true;
    }
    void Set50(f32 v) {
        field_0x50 = v;
        dirty = true;
    }
    void Set54(f32 v) {
        field_0x54 = v;
        dirty = true;
    }
    void Set58(f32 v) {
        dirty = true;
        field_0x58 = v;
    }
};

void fn_710019d57c(UnkGlyphBatch257* self, u32 index, u32 sub, const CVector2D* size);
void fn_710019d5e0(UnkGlyphBatch257* self, u32 index, u32 sub, const UnkGlyphWords257* words, const CVector2D* pos);
void fn_710019d660(UnkGlyphBatch257* self, u32 index, u32 sub, const CVector2D* offset);
void fn_710019d6c4(UnkGlyphBatch257* self, u32 index, u32 sub, f32 width);
void fn_710019d724(UnkGlyphBatch257* self, u32 index, u32 sub, const CVector4D* color);

// A colour, white unless set from a tag's digit.
struct UnkTint257 : CVector4D {
    UnkTint257() {
        x = 1.0f;
        y = 1.0f;
        z = 1.0f;
        w = 1.0f;
    }

    void Set(f32 r, f32 g, f32 b, f32 a) {
        x = r;
        y = g;
        z = b;
        w = a;
    }
    // The colour of a tag's digit, 1 to 7; white for another.
    void SetFromDigit(u32 digit) {
        const u32 i = digit - '1';
        f32 r = 1.0f;
        f32 g = 1.0f;
        f32 b = 1.0f;
        if (i < 7) {
            r = g_unk_7101648a94[static_cast<s32>(i)];
            g = g_unk_7101648ab0[static_cast<s32>(i)];
            b = g_unk_7101648acc[static_cast<s32>(i)];
        }
        Set(r, g, b, 1.0f);
    }
};

// The components' products.
inline CVector2D operator*(CVector2D a, CVector2D b) {
    return CVector2D{a.x * b.x, a.y * b.y};
}

struct UnkTextBox257 {
    u8 pad_0x0[0x78];
    UnkGlyphBatch257* batch;  // 0x78
    UnkFrameSource* font;     // 0x80
    u8 pad_0x88[0x30];
    const u32* text;  // 0xb8
    u32 length;       // 0xc0
    u8 pad_0xc4[0xc];
    CVector2D scale;  // 0xd0
    u8 pad_0xd8[0xc];
    u32 tintDigit;  // 0xe4

    const u32* Text() const { return text ? text : g_unk_7101648434; }
    u32 Length() const {
        u32 n = length;
        return text ? n : 0;
    }

    bool IsColorTag(u32 i) const {
        if (i + 4 > Length())
            return false;
        const u32* s = Text();
        return __builtin_expect(s[i] == '{' && s[i + 3] == '}', 1) && s[i + 2] - '0' <= 9 && (s[i + 1] | 0x20) == 'c';
    }
};

// CLEANUP(steering): __builtin_expect in IsColorTag: which values of the loop keep a register.
void fn_71001c4070(UnkTextBox257* self) {
    const u32* s = self->Text();
    u32 n = self->text ? self->length : 0;

    {
        const f32 height = fn_71001bd59c(reinterpret_cast<UnkUnit250Shorts_b65a1*>(self->font)) * self->scale.y;
        const f32 base = fn_71001bd628(self->font) * self->scale.y;
        self->batch->Set4c(height);
        self->batch->Set50(fn_71000768f0(base));
    }
    {
        const CVector2D cell = {fn_71001bd634(reinterpret_cast<UnkUnit250Shorts_b65a1*>(self->font)) * self->scale.x,
                                fn_71001bd644(reinterpret_cast<UnkUnit250Shorts_b65a1*>(self->font)) * self->scale.y};
        self->batch->Set54(cell.x);
        self->batch->Set58(cell.y);
    }

    UnkTint257 color;
    {
        const u32 digit = self->tintDigit;
        UnkTint257 tint;
        tint.SetFromDigit(digit);
        fn_710007b518(&color, &tint);
    }

    u32 escape = 0;
    u32 glyph = 0;
    for (u32 i = 0; i < n; i++) {
        u32 c = s[i];
        if (escape == 0 && c - 1 < 9) {
            escape = c;
            continue;
        }
        if (self->IsColorTag(i)) {
            const u32 digit = s[i + 2];
            UnkTint257 tint;
            tint.SetFromDigit(digit);
            fn_710007b518(&color, &tint);
            i += 3;
            continue;
        }

        CVector2D size = {0.0f, 0.0f};
        UnkGlyphWords257 words = {0, 0};
        CVector2D pos = {0.0f, 0.0f};
        CVector2D offset = {0.0f, 0.0f};
        f32 width = 0.0f;
        if (escape == 9) {
            width = c;
        } else {
            u32 frame = fn_71001bd620(self->font, c);
            fn_71001bd5a8(self->font, frame, &size);
            fn_71001bd454(reinterpret_cast<UnkUnit250_A1b71*>(self->font), frame,
                          reinterpret_cast<UnkWordPair_A1b71*>(&words), reinterpret_cast<UnkPos2_A1b71*>(&pos));
            fn_71001bd548(self->font, frame, &width);
            fn_71001bd4e8(self->font, frame, &offset);
        }
        {
            UnkGlyphBatch257* batch = self->batch;
            const CVector2D scaled_size = self->scale * size;
            fn_710019d57c(batch, glyph, 0, &scaled_size);
        }
        fn_710019d5e0(self->batch, glyph, 0, &words, &pos);
        {
            UnkGlyphBatch257* batch = self->batch;
            const CVector2D scaled_offset = self->scale * offset;
            fn_710019d660(batch, glyph, 0, &scaled_offset);
        }
        fn_710019d6c4(self->batch, glyph, 0, width * self->scale.x);
        fn_710019d724(self->batch, glyph, 0, &color);
        glyph++;
        escape = 0;
    }
}
