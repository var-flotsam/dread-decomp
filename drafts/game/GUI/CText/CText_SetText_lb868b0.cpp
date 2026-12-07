// GUI::CText unit: sets the text of a label from a wide text, rebuilding the character string and, when it
// differs from the held one, storing it and calling the update virtual. Names and layouts are placeholders.
#include "base/global/CRntString.h"
#include "base/global/timeline/CEvent.h"
#include "game/UnkTU2553.h"
#include "types.h"

extern char g_unk_7101a9fcd0[];

struct UnkLayoutText {
    const void* vtable;
    const char32_t* chars;
    u32 count;
    u8 pad_0x14[0xc];
};

void fn_7100066d4c(UnkLayoutText* self, const UnkLayoutText* other);
void fn_7100067430(UnkLayoutText* self, u32 c);
void fn_7100066a30(void* self, void* allocator);
void fn_7100066eac(void* self);
bool fn_7100067130(const UnkLayoutText* self, const UnkLayoutText* other);
bool fn_71000671a0(const UnkLayoutText* self, const UnkLayoutText* other);

// A text with an inline 256-character buffer behind it.
struct UnkInlineText : UnkLayoutText {
    const void* alloc_vtable;  // 0x20
    u8 buffer[0x100];
    u64 field_0x128;
    u32 field_0x130;

    UnkInlineText() {
        vtable = g_unk_7101a9fcd0 + 0x10;
        fn_7100066a30(this, &alloc_vtable);
        vtable = g_unk_7101a9fcd0 + 0x10;
        field_0x130 = 0;
        field_0x128 = 0;
        alloc_vtable = reinterpret_cast<char*>(g_inline_string_256_allocator_vtable) + 0x10;
        fn_7100066af0(this, reinterpret_cast<const char32_t*>(g_unk_7101648434));
    }
    ~UnkInlineText() {
        vtable = g_unk_7101a9fcd0 + 0x10;
        fn_7100066eac(this);
        fn_7100066e44(this);
    }
};

struct UnkTextHolder {
    virtual void vf_0x0();
    u8 pad_0x8[0x1f0];
    UnkLayoutText text;      // 0x1f8
    u8 pad_0x218[0x0];
    UnkLayoutText shown;     // 0x218
    virtual void Update();   // placeholder slot
};

void fn_7100b868b0(UnkTextHolder* self, UnkLayoutText* text) {
    if (fn_7100067130(&self->text, text))
        return;
    UnkInlineText built;
    s32 n = text->chars ? text->count : 0;
    UnkInlineText spare;
    for (s32 i = 0; i < n; i++) {
        const u32* chars = reinterpret_cast<const u32*>(text->chars);
        if (!chars)
            chars = g_unk_7101648434;
        fn_7100067430(&built, chars[i]);
    }
    if (fn_71000671a0(&self->shown, &built)) {
        fn_7100066d4c(&self->shown, &built);
        fn_7100066d4c(&self->text, text);
        self->Update();
    }
}
