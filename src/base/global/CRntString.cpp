// base::global::CRntString: assignment (whole or a counted prefix), construction from a literal or
// a string id, concatenation, appending, comparisons, searches and trimming.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <ctype.h>
#include <string.h>

#include "base/UnkNamedRegistry.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "base/global/CStrId.h"
#include "game/UnkTU57.h"

using base::global::CRntString;

// The length of a C string, 0 when null.
static inline u32 TextLength(const char* str) {
    return str ? strlen(str) : 0;
}

// Replaces the string with a copy of `str` (or an empty block of `length` + 1 bytes when str is
// null).
void CRntString_SetText(CRntString* self, const char* str, u32 length, s64 key) {
    if (self->borrowed)
        return;
    if (self->data) {
        if (self->data == str)
            return;
        if (self->data != g_rnt_string_empty_text)
            self->GetAllocator()->Free(self->data);
        self->data = nullptr;
        self->length = 0;
        self->key = -1;
    }
    if (!str && !length)
        return;
    self->data = static_cast<char*>(self->GetAllocator()->Allocate(length + 1, 8, 0x11));
    strcpy(self->data, length && str ? str : g_rnt_string_empty_text);
    self->length = strlen(self->data);
    self->key = key;
}

void CRntString_ConstructFromCString(CRntString* self, const char* str) {
    self->share_allocator = false;
    self->borrowed = false;
    self->data = nullptr;
    self->length = 0;
    self->key = -1;
    self->allocator = nullptr;
    const u32 length = TextLength(str);
    CRntString_SetText(self, str, length, StringCrc64(str, length));
}

// Assigns a literal.
void CRntString_AssignCString(CRntString* self, const char* str) {
    const u32 length = TextLength(str);
    CRntString_SetText(self, str, length, StringCrc64(str, length));
}

// The pooled string data behind a string id, as copying it into a CRntString sees it.
struct UnkPooledString {
    u8 unk_0x0[0x10];
    const char* str;
    u32 length;
    u8 unk_0x1c[0x14];
    s64 key;  // +0x30
    u8 unk_0x38[0xc];
    u32 copies;  // +0x44
};

struct UnkPooledStrId {
    UnkPooledString* data;
};

// Assigns a string id's text (and counts the copy in the pool).
void CRntString_AssignStrId(CRntString* self, const UnkPooledStrId* id) {
    ++id->data->copies;
    UnkPooledString* d = id->data;
    CRntString_SetText(self, d->str ? d->str : "", d->length, d->key);
}

void CRntString_ConstructFromStrId(CRntString* self, const UnkPooledStrId* id) {
    self->borrowed = false;
    self->data = nullptr;
    self->length = 0;
    self->key = -1;
    self->allocator = nullptr;
    CRntString_AssignStrId(self, id);
}

// Finds `c` from `start` on; -1 when absent.
s32 CRntString_FindChar(const CRntString* self, char c, u32 start) {
    for (u32 i = start; i < self->length; ++i)
        if (self->data[i] == c)
            return i;
    return -1;
}

// Finds `c` from `start` backwards (from the end when start is negative); -1 when absent.
s32 CRntString_FindLastChar(const CRntString* self, char c, s32 start) {
    if (start < 0) {
        start = self->length - 1;
        if (start < 0)
            return -1;
    }
    for (s32 i = start; i >= 0; --i)
        if (self->data[i] == c)
            return i;
    return -1;
}

bool CRntString_Contains(const CRntString* self, const char* str) {
    return self->data && strstr(self->data, str);
}

bool CRntString_ContainsString(const CRntString* self, const CRntString* other) {
    return self->data && strstr(self->data, other->data ? other->data : "");
}

bool CRntString_StartsWith(const CRntString* self, const CRntString* prefix) {
    if (!self->data)
        return false;
    u32 n = prefix->length;
    if (self->length < n)
        return false;
    for (u32 i = 0; i < n; ++i)
        if ((prefix->data ? prefix->data : "")[i] != self->data[i])
            return false;
    return true;
}

bool CRntString_EndsWith(const CRntString* self, const char* suffix) {
    if (!self->data)
        return false;
    size_t n = strlen(suffix);
    if (n > self->length)
        return false;
    return strcmp(suffix, self->data + (self->length - n)) == 0;
}

// Case-insensitive equality with a C string.
bool CRntString_EqualsIgnoreCase(const CRntString* self, const char* str) {
    const u8* a = reinterpret_cast<const u8*>(self->data);
    const u8* b = reinterpret_cast<const u8*>(str);
    u8 c;
    s32 d = 0;
    if (a != b) {
        c = *a;
        d = tolower(c) - tolower(*b);
        while (d == 0 && c) {
            ++a;
            ++b;
            c = *a;
            d = tolower(c) - tolower(*b);
        }
    }
    return d == 0;
}

// The same over at most `n` characters.
bool CRntString_EqualsIgnoreCaseN(const CRntString* self, const char* str, u32 n) {
    const u8* b = reinterpret_cast<const u8*>(str);
    const u8* a = reinterpret_cast<const u8*>(self->data);
    s32 d = 0;
    if (n && a != b) {
        do {
            u8 c = *a;
            d = tolower(c) - tolower(*b);
            if (!c || d)
                break;
            ++b;
            ++a;
        } while (--n);
    }
    return d == 0;
}

// Appends one character.
CRntString* CRntString_AppendChar(CRntString* self, char c) {
    char buffer[2] = {c, 0};
    CRntString_AppendText(self, buffer, 1);
    return self;
}

// Concatenation.
CRntString CRntString_Concat(const CRntString* a, const CRntString* b) {
    const char* a_data = a->data;
    u32 a_length = a->length;
    u32 total = a_length + b->length;
    const char* b_data = b->data;
    CRntString result;
    CRntString_SetText(&result, nullptr, total, 0);
    if (total) {
        if (a_data)
            strcpy(result.data, a_data);
        if (b_data)
            strcpy(result.data + a_length, b_data);
        result.length = strlen(result.data);
        result.key = StringCrc64(result.data, result.length);
    }
    return result;
}

CRntString CRntString_ConcatCStringFirst(const char* a, const CRntString* b) {
    u32 a_length = a ? strlen(a) : 0;
    const char* b_data = b->data;
    u32 b_length = b->length;
    CRntString result;
    u32 total = a_length + b_length;
    CRntString_SetText(&result, nullptr, total, 0);
    if (total) {
        if (a)
            strcpy(result.data, a);
        if (b_data)
            strcpy(result.data + a_length, b_data);
        result.length = strlen(result.data);
        result.key = StringCrc64(result.data, result.length);
    }
    return result;
}

// Orders null and empty strings after all others.
static inline s32 Compare(const char* a, const char* b) {
    if (a == b)
        return 0;
    bool a_empty = !a || !*a;
    bool b_empty = !b || !*b;
    if (a_empty && b_empty)
        return 0;
    if (a_empty)
        return 1;
    if (b_empty)
        return -1;
    return strcmp(a, b);
}

bool CRntString_EqualsCString(const CRntString* self, const char* str) {
    if (self->length != (str ? (u32)strlen(str) : 0))
        return false;
    return Compare(self->data, str) == 0;
}

bool CRntString_Less(const CRntString* a, const CRntString* b) {
    return Compare(a->data, b->data) < 0;
}

// A temporary string: CRntString's fields; its destructor is the body of fn_710007ecd4.
struct UnkTempString {
    char* data;
    u32 length;
    base::IAllocator* allocator;
    bool share_allocator;
    s64 key;
    bool borrowed;

    explicit UnkTempString(base::IAllocator* string_allocator = nullptr) {
        share_allocator = false;
        borrowed = false;
        data = nullptr;
        length = 0;
        key = -1;
        allocator = string_allocator;
    }
    UnkTempString(const char* str, u32 count) : UnkTempString() { CRntString_AssignPrefix(Str(), str, count); }
    ~UnkTempString() { Clear(); }

    void Clear() {
        if (!borrowed) {
            if (!data)
                return;
            if (data != g_rnt_string_empty_text)
                GetAllocator()->Free(data);
        }
        data = nullptr;
        key = -1;
        length = 0;
    }
    CRntString* Str() { return reinterpret_cast<CRntString*>(this); }
    base::IAllocator* GetAllocator() const { return allocator ? allocator : GetDefaultAllocator(); }
};
static_assert(sizeof(UnkTempString) == sizeof(CRntString), "UnkTempString layout");

// The same with 0x100 bytes of inline storage and its allocator object, which starts at +0x30.
struct UnkTempInlineString256 : UnkTempString {
    void** allocator_vtable;  // +0x30
    u8 buffer[0x100];
    u64 field_0x138;
    u32 field_0x140;

    UnkTempInlineString256(const char* str, u32 count)
        : UnkTempString(reinterpret_cast<base::IAllocator*>(&allocator_vtable)) {
        allocator_vtable = g_inline_string_256_allocator_vtable + 2;
        field_0x138 = 0;
        field_0x140 = 0;
        CRntString_AssignPrefix(Str(), str, count);
    }
    ~UnkTempInlineString256() { Clear(); }
};

// Assigns a temporary's text and key.
inline void AssignText_710007e7f8(CRntString* self, const UnkTempString& other) {
    const u32 length = other.length;
    CRntString_SetText(self, other.data, length, other.key);
}

// Appends `length` characters of `str`. Short strings are rebuilt through a stack copy; long ones
// through a temporary.
void CRntString_AppendText(CRntString* self, const char* str, u32 length) {
    if (!length || self->borrowed)
        return;
    s32 old = self->length;
    char* data = self->data;
    char buffer[256];
    if (old < 256) {
        strcpy(buffer, data ? data : "");
        CRntString_SetText(self, nullptr, old + length, 0);
        strcpy(self->data, buffer);
        strcpy(self->data + old, str);
        char* d = self->data;
        self->length = strlen(d);
        self->key = StringCrc64(d, self->length);
    } else {
        u32 total = (u32)old + length;
        UnkTempString temporary;
        if (total) {
            temporary.data = static_cast<char*>(GetDefaultAllocator()->Allocate(total + 1, 8, 0x11));
            *temporary.data = 0;
            if (data)
                strcpy(temporary.data, data);
            if (str)
                strcpy(temporary.data + (u32)old, str);
            temporary.length = strlen(temporary.data);
            temporary.key = StringCrc64(temporary.data, temporary.length);
        }
        AssignText_710007e7f8(self, temporary);
    }
}

// Replaces the string with the first `count` characters of `str`, its own text, through a temporary.
static inline void AssignOwnPrefix(CRntString* self, const char* str, u32 count) {
    if (count < 0x100) {
        UnkTempInlineString256 temporary(str, count);
        AssignText_710007e7f8(self, temporary);
    } else {
        UnkTempString temporary(str, count == 0xffffffff ? self->length : count);
        AssignText_710007e7f8(self, temporary);
    }
}

// Replaces the string with the first `length` characters of `str` (fewer when it is shorter); a length
// of 0 clears it. The string's own text is copied through a temporary.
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
    u32 count = TextLength(str);
    if (count >= length)
        count = length;
    if (self->data == str) {
        AssignOwnPrefix(self, str, count);
        return;
    }
    CRntString_SetText(self, nullptr, count, 0);
    strncpy(self->data, str, count);
    self->data[count] = 0;
    self->length = count;
    self->key = StringCrc64(self->data, count);
}

static inline bool IsTrimSpace(u8 c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

// Removes leading spaces, tabs and line breaks (a borrowed string is left alone).
void CRntString_TrimStart(CRntString* self) {
    if (self->borrowed)
        return;
    u32 start = 0;
    while (start < self->length && IsTrimSpace(self->data[start]))
        ++start;
    if (start != 0) {
        if (self->length < 0x100) {
            UnkTempInlineString256 temporary(self->data + start, self->length - start);
            AssignText_710007e7f8(self, temporary);
        } else {
            UnkTempString temporary(self->data + start, self->length - start);
            AssignText_710007e7f8(self, temporary);
        }
    }
}

// Removes trailing spaces, tabs and line breaks (a borrowed string is left alone).
void CRntString_TrimEnd(CRntString* self) {
    if (self->borrowed)
        return;
    const s32 length = self->length;
    s32 count = length;
    while (count > 0 && IsTrimSpace(self->data[count - 1]))
        --count;
    if (count != length) {
        if (count < 0x100) {
            UnkTempInlineString256 temporary(self->data, count == -1 ? length : count);
            AssignText_710007e7f8(self, temporary);
        } else {
            UnkTempString temporary(self->data, count);
            AssignText_710007e7f8(self, temporary);
        }
    }
}
