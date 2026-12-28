// GUI::CText unit: sets a label's wide text. Unless it equals the held one, its characters are appended to a
// local text which, when it differs from the shown one, is stored with the source and the label updated.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/timeline/CEvent.h"
#include "game/GUI/CText.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkWideTextCmp;

bool fn_71000671a0(const UnkWideTextCmp* self, const UnkWideTextCmp* other);

// The members of CEvent.h's UnkLayoutText that this setter reads.
struct UnkWideText_lb868b0 {
    void* vtable;
    const char32_t* chars;  // 0x8
    u32 count;              // 0x10
    u8 pad_0x14[0xc];

    s32 Length() const {
        const u32 size = count;
        return chars ? size : 0;
    }
    const char32_t* Chars() const {
        return chars ? chars : reinterpret_cast<const char32_t*>(g_unk_7101648434);
    }
};

struct UnkTextStorage_lb868b0 {
    void* vtable;
    u8 pad_0x8[0x100];
    void* field_0x108;
    u32 field_0x110;
};

static inline UnkLayoutText* AsLayout(UnkWideText_lb868b0* text) {
    return reinterpret_cast<UnkLayoutText*>(text);
}

static inline const UnkLayoutText* AsLayout(const UnkWideText_lb868b0* text) {
    return reinterpret_cast<const UnkLayoutText*>(text);
}

struct UnkTextBase_lb868b0 : UnkWideText_lb868b0 {
    char* Raw() { return reinterpret_cast<char*>(this); }

    explicit UnkTextBase_lb868b0(void* allocator) {
        vtable = g_unk_7101a9fcd0 + 0x10;
        fn_7100066a30(Raw(), static_cast<char*>(allocator));
    }
    ~UnkTextBase_lb868b0() { fn_7100066e44(this); }
};

// A text with 0x100 bytes of inline storage behind it.
struct UnkInlineText_lb868b0 : UnkTextBase_lb868b0 {
    UnkTextStorage_lb868b0 storage;

    explicit UnkInlineText_lb868b0(const char32_t* source) : UnkTextBase_lb868b0(&storage) {
        vtable = g_unk_7101a9fcd0 + 0x10;
        storage.field_0x108 = nullptr;
        storage.vtable = g_inline_string_256_allocator_vtable + 2;
        storage.field_0x110 = 0;
        fn_7100066af0(AsLayout(this), source);
    }
    ~UnkInlineText_lb868b0() {
        vtable = g_unk_7101a9fcd0 + 0x10;
        fn_7100066eac(Raw());
    }
};

struct UnkTextLabel_lb868b0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();

    u8 pad_0x8[0x1f0];
    UnkWideText_lb868b0 text;   // 0x1f8
    UnkWideText_lb868b0 shown;  // 0x218
};

static inline const UnkWideTextCmp* AsCmp(const UnkWideText_lb868b0* text) {
    return reinterpret_cast<const UnkWideTextCmp*>(text);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100b868b0(char* self, UnkNumberText_b41a3* text) {
    UnkTextLabel_lb868b0* label = reinterpret_cast<UnkTextLabel_lb868b0*>(self);
    const UnkWideText_lb868b0* source = reinterpret_cast<const UnkWideText_lb868b0*>(text);
    if (fn_7100067130(AsCmp(&label->text), AsCmp(source)))
        return;
    UnkInlineText_lb868b0 built(reinterpret_cast<const char32_t*>(g_unk_7101648434));
    const s32 length = source->Length();
    UnkInlineText_lb868b0 spare(reinterpret_cast<const char32_t*>(g_unk_7101648434));
    for (s32 i = 0; i < length; ++i)
        fn_7100067430(AsLayout(&built), source->Chars()[i]);
    if (fn_71000671a0(AsCmp(&label->shown), AsCmp(&built))) {
        fn_7100066d4c(AsLayout(&label->shown), AsLayout(&built));
        fn_7100066d4c(AsLayout(&label->text), AsLayout(source));
        label->vf_0x88();
    }
}
