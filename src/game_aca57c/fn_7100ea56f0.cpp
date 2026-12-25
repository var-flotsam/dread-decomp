// Sets a record's number and builds its two ids from a base string: the string with the number
// appended, and then with "_border" appended as well.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "UnkBufferString.h"
#include "base/UnkPooledStrId.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkIdWord.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::StrIdBase;
using base::global::StringPoolEntry;
using base::global::StringPool;

using UnkString20 = UnkBufferString<0x20, g_unk_7101a1b5a0>;

// A string id taking over another (CStrId's move-assignment).
struct UnkAssignedStrId {
    StringPoolEntry* data;

    void operator=(base::UnkPooledString&& other) {
        StringPool* pool = g_string_pool;
        if (pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
        }
        data = other.data;
        other.data = &pool->empty;
    }
};

extern u8 g_unk_71729cdad8[] __attribute__((visibility("hidden")));

struct UnkNumberedIds {
    u32 field_0x0;
    u32 field_0x4;
    UnkAssignedStrId field_0x8;
    UnkAssignedStrId field_0x10;
};

struct UnkTempStrIdT : base::UnkPooledString {
    UnkTempStrIdT(const UnkString20& str) {
        CStrId_ConstructFromRntString(reinterpret_cast<StrIdBase*>(this), *str.Str(), true);
    }
};

// NON_MATCHING(major): fails tools/equiv_test.py --any-kind (2026-12-04). Was minor: the original keeps the moved-from temporary's empty-string stores (it
// outlives the string here), which ours drops as dead.
void fn_7100ea56f0(UnkNumberedIds* self, u32 number) {
    self->field_0x4 = number;
    UnkString20 str;
    CRntString_AssignStrId(&str, g_unk_71729cdad8);
    fn_710007f634(&str, self->field_0x4);
    self->field_0x8 = UnkTempStrIdT(str);
    CRntString_AppendCString(&str, "_border");
    self->field_0x10 = UnkTempStrIdT(str);
}

// Builds a record's id from a string, with "[suffix]" appended when the suffix isn't empty, and
// takes the word after the string.
using UnkString80 = UnkBufferString<0x80, g_unk_7101a1b750>;

struct UnkSuffix {
    const char* data;
};

struct UnkStringWord {
    u8 field_0x0[0xc8];
    u64 field_0xc8;
};

void fn_7100ae9bb0(UnkIdWord* self, const UnkStringWord* source, const UnkSuffix* suffix) {
    self->field_0x8 = source->field_0xc8;
    UnkString80 str;
    CRntString_Assign(str.Str(), reinterpret_cast<const base::global::CRntString*>(source));
    if (suffix->data && suffix->data[0]) {
        CRntString_AppendChar(str.Str(), '[');
        CRntString_Append(str.Str(), reinterpret_cast<const base::global::CRntString*>(suffix));
        CRntString_AppendChar(str.Str(), ']');
    }
    base::UnkPooledString id;
    CStrId_ConstructFromRntString(reinterpret_cast<StrIdBase*>(&id), *str.Str(), true);
    self->id.~UnkStrIdTwoStep();
    self->id.data = id.data;
}
