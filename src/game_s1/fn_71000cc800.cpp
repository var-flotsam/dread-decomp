// Assignment of a string id from a string object (fn_7100000850 builds the new id on the default
// pool, fn_710001a270 on the file-path pool): unless the string is the id itself, the old id is
// released (reset to the empty string) and the new one taken over. fn_71000cc800, fn_71000ccca8
// and fn_71000ccd84 use the default pool, fn_71000cc890 the file-path pool.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/UnkDestructors.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "types.h"

using base::global::CRntString;
using base::global::StringPoolEntry;

static inline void BuildId(base::UnkStrIdMember*, StringPoolEntry** out, const CRntString* str) {
    CStrId_ConstructFromRntString(reinterpret_cast<base::global::StrIdBase*>(out), *str, true);
}
static inline void BuildId(base::UnkStrIdMemberOf<g_file_path_pool>*, StringPoolEntry** out, const CRntString* str) {
    fn_710001a270(reinterpret_cast<base::global::FilePathStrIdBase*>(out), *str, true);
}

template <base::global::StringPool*& Pool>
static inline base::UnkStrIdMemberOf<Pool>* AssignFromString(base::UnkStrIdMemberOf<Pool>* self,
                                                             const CRntString* str) {
    if (reinterpret_cast<const CRntString*>(self) != str) {
        StringPoolEntry* data;
        BuildId(self, &data, str);
        using Id = base::UnkStrIdMemberOf<Pool>;
        self->~Id();
        self->data = data;
    }
    return self;
}

base::UnkStrIdMember* AssignStrIdFromRntString(base::UnkStrIdMember* self, const CRntString* str) {
    return AssignFromString(self, str);
}

base::UnkStrIdMemberOf<g_file_path_pool>* AssignFilePathStrIdFromRntString(base::UnkStrIdMemberOf<g_file_path_pool>* self,
                                                         const CRntString* str) {
    return AssignFromString(self, str);
}

base::UnkStrIdMember* fn_71000ccca8(base::UnkStrIdMember* self, const CRntString* str) {
    return AssignFromString(self, str);
}

base::UnkStrIdMember* fn_71000ccd84(base::UnkStrIdMember* self, const CRntString* str) {
    return AssignFromString(self, str);
}
