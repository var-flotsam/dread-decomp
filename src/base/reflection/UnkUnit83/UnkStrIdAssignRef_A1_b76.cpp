// Assignment of a string id from a refcounted object that holds a string (the counterpart of
// fn_71000cc800/fn_71000cc890, src/game_s1/fn_71000cc800.cpp, through a handle): the handle's
// object is retained (count at +0x44), then the id is built from its string at +0x10 and replaces
// the old one. fn_71000cce60 builds it on the file-path pool, fn_71000ccf08 on the default pool.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/UnkDestructors.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "types.h"

using base::global::CRntString;
using base::global::StringPoolEntry;


typedef u32 UnkAliasU32A1;

struct UnkStringHolderA1 {
    u8 pad_0x0[0x10];
    CRntString str;  // +0x10
    u8 pad_after[0x44 - 0x10 - sizeof(CRntString)];
    UnkAliasU32A1 ref_count;  // +0x44 (may alias: the original reloads the handle after the increment)
};


static inline void BuildIdA1(base::UnkStrIdMember*, StringPoolEntry** out, const CRntString* str) {
    CStrId_ConstructFromRntString(reinterpret_cast<base::global::StrIdBase*>(out), *str, true);
}
static inline void BuildIdA1(base::UnkStrIdMemberOf<g_file_path_pool>*, StringPoolEntry** out, const CRntString* str) {
    fn_710001a270(reinterpret_cast<base::global::FilePathStrIdBase*>(out), *str, true);
}

template <base::global::StringPool*& Pool>
static inline base::UnkStrIdMemberOf<Pool>* AssignFromHolder(base::UnkStrIdMemberOf<Pool>* self,
                                                             UnkStringHolderA1** holder) {
    if (reinterpret_cast<void*>(holder) != reinterpret_cast<void*>(self)) {
        ++*reinterpret_cast<UnkAliasU32A1*>(&(*holder)->ref_count);
        StringPoolEntry* data;
        BuildIdA1(self, &data, &(*holder)->str);
        using Id = base::UnkStrIdMemberOf<Pool>;
        self->~Id();
        self->data = data;
    }
    return self;
}

base::UnkStrIdMemberOf<g_file_path_pool>* fn_71000cce60(base::UnkStrIdMemberOf<g_file_path_pool>* self,
                                                         UnkStringHolderA1** holder) {
    return AssignFromHolder(self, holder);
}

base::UnkStrIdMember* AssignCStrIdFromStringHolderHandle(base::UnkStrIdMember* self, UnkStringHolderA1** holder) {
    return AssignFromHolder(self, holder);
}
