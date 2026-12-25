// base::global::CRntString: assignment of a counted prefix of a C string (fn_710007e7f8).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/global/CRntStringAssign.h"
#include "base/global/CStrId.h"

using base::IAllocator;
using base::global::CRntString;

// A string with 0x100 bytes of inline storage: its allocator (the object at +0x30, a block of
// the same sort as the one in src/game/GUI/CIngameMenu/fn_7100b2de48.cpp) hands out that storage.
struct UnkInlineString256 {
    CRntString str;
    char* allocator_vtable;  // +0x30
    u8 buffer[0x100];
    u64 field_0x138;
    u32 field_0x140;
};

// The string's clear (fn_710007ed40) and destructor (fn_710007ecd4) are one body: both are inlined
// into the temporaries' destruction here, one after the other.
static inline void ClearInline(CRntString& s) {
    if (!s.borrowed) {
        if (!s.data)
            return;
        if (s.data != g_rnt_string_empty_text)
            s.GetAllocator()->Free(s.data);
    }
    s.data = nullptr;
    s.length = 0;
    s.key = -1;
}

static inline void ReleaseTemporary(CRntString& s) {
    ClearInline(s);
    ClearInline(s);
}

// NON_MATCHING(major): fails tools/equiv_test.py --any-kind (2026-12-04). Was minor: the two temporaries' destruction (the string's clear and destructor, both
// inlined) is emitted in a different shape: the original keeps the old data pointer in a register
// and tests it again after the clear. Ours also calls the string's destructor (fn_710007ecd4) for each
// temporary where the original has that same body inlined. The behaviour is the same.
void CRntString_AssignPrefix(CRntString* self, const char* str, u32 length) {
    if (self->borrowed)
        return;
    if (length == 0) {
        if (self->data) {
            if (self->data != g_rnt_string_empty_text)
                self->GetAllocator()->Free(self->data);
            self->data = nullptr;
            self->length = 0;
            self->key = -1;
        }
        return;
    }
    u32 n = str ? strlen(str) : 0;
    if (length <= n)
        n = length;
    if (self->data == str) {
        if (n < 0x100) {
            UnkInlineString256 tmp;
            tmp.str.share_allocator = false;
            tmp.str.borrowed = false;
            tmp.str.data = nullptr;
            tmp.str.length = 0;
            tmp.str.key = -1;
            tmp.str.allocator = reinterpret_cast<IAllocator*>(&tmp.allocator_vtable);
            tmp.field_0x138 = 0;
            tmp.field_0x140 = 0;
            tmp.allocator_vtable = reinterpret_cast<char*>(g_inline_string_256_allocator_vtable + 2);
            CRntString_AssignPrefix(&tmp.str, str, n);
            CRntString_SetText(self, tmp.str.data, tmp.str.length, tmp.str.key);
            ReleaseTemporary(tmp.str);
        } else {
            if (n == 0xffffffff)
                n = self->length;
            CRntString tmp;
            tmp.share_allocator = false;
            tmp.borrowed = false;
            tmp.data = nullptr;
            tmp.length = 0;
            tmp.key = -1;
            tmp.allocator = nullptr;
            CRntString_AssignPrefix(&tmp, str, n);
            CRntString_SetText(self, tmp.data, tmp.length, tmp.key);
            ReleaseTemporary(tmp);
        }
    } else {
        CRntString_SetText(self, nullptr, n, 0);
        strncpy(self->data, str, n);
        self->data[n] = 0;
        self->length = n;
        self->key = StringCrc64(self->data, n);
    }
}
