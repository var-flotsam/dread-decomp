// The file-path string id's constructor from a CRntString (fn_710001a270), out of line: the
// counterpart of fn_7100000850 (src/base/global/fn_71000003d4.cpp) on the file-path pool.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/StrIdInline.h"

void fn_710001a270(base::global::FilePathStrIdBase* self, const base::global::CRntString& str, bool flag) {
    self->data = nullptr;
    if (!g_file_path_pool)
        base::global::EnsureFilePathPool();
    const char* text = str.data ? str.data : g_empty_text;
    u32 length = str.length;
    if (length) {
        u64 hash = str.key;
        self->data = StringPool_Find(g_file_path_pool, hash);
        if (self->data)
            ++self->data->ref_count;
        else
            self->data = StringPool_Insert(g_file_path_pool, hash, text, length, flag);
    }
    if (!self->data)
        self->data = &g_file_path_pool->empty;
}

// The constructor from a string (fn_71000166c8): the inline definition's out-of-line copy.
base::global::CFilePathStrId::CFilePathStrId(const char* str, bool flag)
    : CFilePathStrId(base::global::StrIdInline(), str, flag) {}

// Clang 9 ignores an asm label on a constructor, so the address's symbol aliases the complete one.
#if __clang_major__ <= 9
extern "C" void fn_71000166c8() __attribute__((alias("_ZN4base6global14CFilePathStrIdC2EPKcb")));
#endif
