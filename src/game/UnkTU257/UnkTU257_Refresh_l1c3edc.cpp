// UnkTU257: hands a label's changed position, scale, font data and text length to its screen object.
// Control characters 1 to 9 and colour tags "{c<digit>}" are not counted.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2553.h"
#include "game/UnkTextNode257.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkLabelTextNode;
struct UnkScreenObject_710019c90c;
struct UnkScreenObject_710019c9f4;
struct UnkPos_710019c90c;
struct UnkTextBox257;
struct UnkUnit289Target_b50;

void fn_710019c90c(UnkScreenObject_710019c90c* self, const UnkPos_710019c90c* pos);
void fn_710019c9f4(UnkScreenObject_710019c9f4* self, const base::math::Vector3* scale);
void fn_710019cab0(UnkScreenObject_710019c9f4* self, u32 columns, u32 rows);
char* fn_710019d7e4(char* p0);
char* fn_71001bd618(char* p0);
void fn_71001c4070(UnkTextBox257* self);

struct UnkScreen_l1c3edc {
    u8 pad_0x0[0x138];
    u64 field_0x138;

    void SetFontData(const u64& data) { field_0x138 = data; }
    void SetScale(const base::math::Vector3& scale) {
        fn_710019c9f4(reinterpret_cast<UnkScreenObject_710019c9f4*>(this), &scale);
    }
};

static inline UnkScreen_l1c3edc* Screen(UnkTextNode257* self) {
    return reinterpret_cast<UnkScreen_l1c3edc*>(self->layer);
}

static inline const char32_t* Characters(const base::WideString* text) {
    return text->characters ? text->characters : reinterpret_cast<const char32_t*>(g_unk_7101648434);
}

static inline u32 Length(const base::WideString* text) { return text->characters ? text->length : 0; }

// Whether a colour tag "{c<digit>}" (or "{C<digit>}") starts at `i`.
inline bool IsColorTag(const base::WideString& text, u32 length, u32 i) {
    if (i + 4 > length)
        return false;
    const char32_t* s = text.characters;
    return s[i] == U'{' && s[i + 3] == U'}' && s[i + 2] >= U'0' && s[i + 2] <= U'9' &&
           (s[i + 1] == U'c' || s[i + 1] == U'C');
}

inline void ApplyFont(UnkTextNode257* self) {
    Screen(self)->SetFontData(*reinterpret_cast<const u64*>(
        fn_71001bd618(reinterpret_cast<char*>(self->font))));
}

void fn_71001c3edc(UnkUnit289Target_b50* target) {
    UnkTextNode257* self = reinterpret_cast<UnkTextNode257*>(target);
    if (self->font == nullptr)
        return;
    fn_710019c90c(reinterpret_cast<UnkScreenObject_710019c90c*>(self->layer),
                  reinterpret_cast<const UnkPos_710019c90c*>(&self->position));
    Screen(self)->SetScale(base::math::Vector3(self->scale.x, self->scale.y, 1.0f));
    if (self->text_changed) {
        if (self->font_changed) {
            ApplyFont(self);
            self->font_changed = false;
        }
        const char32_t* characters = Characters(&self->text);
        const u32 length = Length(&self->text);
        u32 count = 0;
        u32 control = 0;  // the control character skipped last, until a character is counted
        for (u32 i = 0; i < length; ++i) {
            const char32_t c = characters[i];
            const bool is_control = c >= 1 && c <= 9;
            if (control == 0 && is_control) {
                control = c;
                continue;
            }
            if (IsColorTag(self->text, length, i)) {
                i += 3;
                continue;
            }
            control = 0;
            ++count;
        }
        fn_710019cab0(reinterpret_cast<UnkScreenObject_710019c9f4*>(self->layer), count, 1);
        fn_71001c4070(reinterpret_cast<UnkTextBox257*>(self));
        self->text_changed = false;
    } else if (self->font_changed) {
        ApplyFont(self);
        fn_71001c4070(reinterpret_cast<UnkTextBox257*>(self));
        self->font_changed = false;
    }
    if (self->field_0xe3)
        self->field_0xe3 = false;
    fn_710019d7e4(reinterpret_cast<char*>(self->layer));
}
