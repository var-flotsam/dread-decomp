// From unit 41 of tools/tu_map.py (base::global::timeline::CEvent): assigning a UTF-32 string of
// `count` characters to the localized text of src/base/global/UnkLanguageTextCopy.cpp (0x20 bytes:
// a vtable, the characters at +0x8, their count at +0x10, an allocator at +0x18). The old buffer is
// freed unless it is the shared empty string; the new one comes from the text's allocator (the
// default one when null, flags 0x11).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stddef.h>

#include "base/global/CRntVector.h"
#include "base/global/timeline/CEvent.h"
#include "types.h"

extern "C" size_t wcslen(const wchar_t* s);
extern "C" wchar_t* wcscpy(wchar_t* dst, const wchar_t* src);

struct UnkWideTextBuf {
    void* vtable;
    wchar_t* chars;
    u32 count;
    base::IAllocator* allocator;

    base::IAllocator* GetAllocator() const {
        base::IAllocator* a = allocator;
        if (!a)
            a = GetDefaultAllocator();
        return a;
    }
};
static_assert(sizeof(UnkWideTextBuf) == 0x20, "UnkWideTextBuf layout");

// Allocates room for `n` wide characters from `allocator` (flags 0x11).
static inline wchar_t* AllocateWideChars(base::IAllocator* allocator, u32 n) {
    return static_cast<wchar_t*>(allocator->Allocate(n * sizeof(wchar_t), 8, 0x11));
}

void fn_7100066f68(UnkWideTextBuf* self, const wchar_t* str, u32 count) {
    if (self->chars) {
        if (self->chars == str)
            return;
        if (self->chars != g_unk_7101647684)
            self->GetAllocator()->Free(self->chars);
        self->chars = nullptr;
        self->count = 0;
    }
    if (!str && !count)
        return;
    self->chars = AllocateWideChars(self->GetAllocator(), count + 1);
    wcscpy(self->chars, (count != 0 && str != nullptr) ? str : g_unk_7101647684);
    self->count = wcslen(self->chars);
}
