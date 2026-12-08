// GUI::CText unit (tools/tu_map.py): bumps the use count of the source entry, copies its text into a
// local text with 0x100 bytes of inline storage and, when it differs from the text at 0x1f8, passes it
// to fn_7100b868b0. Names and layouts are placeholders.
#include "base/global/timeline/CEvent.h"
#include "game/GUI/CText.h"
#include "types.h"
#include "base/global/CRntString.h"

struct UnkWideTextCmp;

extern char g_unk_7101a9fcd0[];
char* fn_7100066a30(char* p0, char* p1);
void fn_7100067040(char* p0, char* p1);
void fn_7100066eac(char* p0);
bool fn_7100067130(const UnkWideTextCmp* self, const UnkWideTextCmp* other);

struct UnkTextEntry_lb86a68 {
    u8 pad_0x0[0x10];
    char text[0x34];
    u32 field_0x44;

    void AddRef() { field_0x44++; }
};

struct UnkTextStorage_lb86a68 {
    void* vtable;
    u8 pad_0x8[0x100];
    void* field_0x108;
    u32 field_0x110;
};

struct UnkTextBase_lb86a68 {
    void* vtable;
    u8 pad_0x8[0x18];

    char* Raw() { return reinterpret_cast<char*>(this); }

    explicit UnkTextBase_lb86a68(void* allocator) {
        vtable = g_unk_7101a9fcd0 + 0x10;
        fn_7100066a30(Raw(), static_cast<char*>(allocator));
    }
    ~UnkTextBase_lb86a68() { fn_7100066e44(this); }
};

struct UnkInlineText_lb86a68 : UnkTextBase_lb86a68 {
    UnkTextStorage_lb86a68 storage;

    explicit UnkInlineText_lb86a68(char* source) : UnkTextBase_lb86a68(&storage) {
        vtable = g_unk_7101a9fcd0 + 0x10;
        storage.field_0x108 = nullptr;
        storage.vtable = g_inline_string_256_allocator_vtable + 2;
        storage.field_0x110 = 0;
        fn_7100067040(Raw(), source);
    }
    ~UnkInlineText_lb86a68() {
        vtable = g_unk_7101a9fcd0 + 0x10;
        fn_7100066eac(Raw());
    }
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100b86a68(char* self, UnkTextEntry_lb86a68** entry) {
    (*entry)->AddRef();
    UnkInlineText_lb86a68 text((*entry)->text);
    if (!fn_7100067130(reinterpret_cast<const UnkWideTextCmp*>(self + 0x1f8),
                       reinterpret_cast<const UnkWideTextCmp*>(&text)))
        fn_7100b868b0(self, reinterpret_cast<UnkNumberText_b41a3*>(&text));
}
