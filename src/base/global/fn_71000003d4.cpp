// The string-id constructors, out of line: from a C string (StrIdBase(const char*, bool),
// fn_71000003d4), which game code calls for every CStrId it builds from a literal,
// and from a CRntString (fn_7100000850), which reuses the string's cached CRC-64 as the pool hash.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"  // g_empty_text: the empty string passed when a CRntString has no text
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/StrIdInline.h"
#include "game/UnkTU0.h"

using base::global::CRntString;
using base::global::StrIdBase;
using base::global::StrIdInline;

void CStrId_Construct(StrIdBase* self, const char* str, bool flag) {
    new (self) StrIdBase(StrIdInline(), str, flag);
}

void CStrId_ConstructFromRntString(StrIdBase* self, const CRntString& str, bool flag) {
    self->data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    const char* text = str.data ? str.data : g_empty_text;
    u32 length = str.length;
    if (length) {
        u64 hash = str.key;
        self->data = StringPool_Find(g_string_pool, hash);
        if (self->data)
            ++self->data->ref_count;
        else
            self->data = StringPool_Insert(g_string_pool, hash, text, length, flag);
    }
    if (!self->data)
        self->data = &g_string_pool->empty;
}
