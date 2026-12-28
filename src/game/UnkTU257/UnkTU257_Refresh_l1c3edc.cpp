// UnkTU257: hands a label's changed position, scale, font data and text length to its screen object.
// Control characters 1 to 9 and colour tags "{c<digit>}" are not counted.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2553.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkFrameSource;
struct UnkLabelTextNode;
struct UnkScreenObject_710019c90c;
struct UnkScreenObject_710019c9f4;
struct UnkPos_710019c90c;
struct UnkUnit289Target_b50;

void fn_710019c90c(UnkScreenObject_710019c90c* self, const UnkPos_710019c90c* pos);
void fn_710019c9f4(UnkScreenObject_710019c9f4* self, const base::math::Vector3* scale);
void fn_710019cab0(UnkScreenObject_710019c9f4* self, u32 columns, u32 rows);
char* fn_710019d7e4(char* p0);
char* fn_71001bd618(char* p0);
void fn_71001c4070(UnkLabelTextNode* node);

struct UnkTextBuffer_l1c3edc {
    void* vtable;
    const char32_t* data;  // 0x8
    u32 length;            // 0x10

    const char32_t* Data() const {
        return data ? data : reinterpret_cast<const char32_t*>(g_unk_7101648434);
    }
    u32 Length() const { return data ? length : 0; }
};

struct UnkScreen_l1c3edc {
    u8 pad_0x0[0x138];
    u64 field_0x138;

    void SetFontData(const u64& data) { field_0x138 = data; }
    void SetScale(const base::math::Vector3& scale) {
        fn_710019c9f4(reinterpret_cast<UnkScreenObject_710019c9f4*>(this), &scale);
    }
};

struct UnkTextNode_l1c3edc {
    u8 pad_0x0[0x78];
    UnkScreen_l1c3edc* screen;  // 0x78
    UnkFrameSource* font;       // 0x80
    u8 position[0xc];           // 0x88
    f32 scale_x;                // 0x94
    f32 scale_y;                // 0x98
    u8 pad_0x9c[0x14];
    UnkTextBuffer_l1c3edc text;  // 0xb0
    u8 pad_0xc8[0x19];
    bool font_changed;  // 0xe1
    bool text_changed;  // 0xe2
    bool field_0xe3;
};
static_assert(__builtin_offsetof(UnkTextNode_l1c3edc, text) == 0xb0, "layout");
static_assert(__builtin_offsetof(UnkTextNode_l1c3edc, font_changed) == 0xe1, "layout");

// Whether a colour tag "{c<digit>}" (or "{C<digit>}") starts at `i`.
inline bool IsColorTag(const UnkTextBuffer_l1c3edc& text, u32 length, u32 i) {
    if (i + 4 > length)
        return false;
    const char32_t* s = text.data;
    return s[i] == U'{' && s[i + 3] == U'}' && s[i + 2] >= U'0' && s[i + 2] <= U'9' &&
           (s[i + 1] == U'c' || s[i + 1] == U'C');
}

inline void ApplyFont(UnkTextNode_l1c3edc* self) {
    self->screen->SetFontData(*reinterpret_cast<const u64*>(
        fn_71001bd618(reinterpret_cast<char*>(self->font))));
}

void fn_71001c3edc(UnkUnit289Target_b50* target) {
    UnkTextNode_l1c3edc* self = reinterpret_cast<UnkTextNode_l1c3edc*>(target);
    if (self->font == nullptr)
        return;
    fn_710019c90c(reinterpret_cast<UnkScreenObject_710019c90c*>(self->screen),
                  reinterpret_cast<const UnkPos_710019c90c*>(self->position));
    self->screen->SetScale(base::math::Vector3(self->scale_x, self->scale_y, 1.0f));
    if (self->text_changed) {
        if (self->font_changed) {
            ApplyFont(self);
            self->font_changed = false;
        }
        const char32_t* characters = self->text.Data();
        const u32 length = self->text.Length();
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
        fn_710019cab0(reinterpret_cast<UnkScreenObject_710019c9f4*>(self->screen), count, 1);
        fn_71001c4070(reinterpret_cast<UnkLabelTextNode*>(self));
        self->text_changed = false;
    } else if (self->font_changed) {
        ApplyFont(self);
        fn_71001c4070(reinterpret_cast<UnkLabelTextNode*>(self));
        self->font_changed = false;
    }
    if (self->field_0xe3)
        self->field_0xe3 = false;
    fn_710019d7e4(reinterpret_cast<char*>(self->screen));
}
