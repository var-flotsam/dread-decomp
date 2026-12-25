// base::tunable::CTunable's unit: sets a third string id from two others: the second when the first is
// empty, else the first's text, "|" and the second's text.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNamedRegistry.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

// A named object (prefix at 0x8, short class name at 0x10) that also keeps the joined id.
struct UnkJoinedNamedObject_l136f38 : base::UnkNamedObject {
    CStrId joined;  // 0x18
};
static_assert(__builtin_offsetof(UnkJoinedNamedObject_l136f38, joined) == 0x18, "layout");

// The id's string, counting the read.
inline const CRntString& IdString(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

inline CRntString operator+(const CRntString& a, const char* b) {
    return CRntString_ConcatCString(&a, b);
}

inline CRntString operator+(const CRntString& a, const CRntString& b) {
    return CRntString_Concat(&a, &b);
}

void fn_7100136f38(base::UnkNamedObject* obj) {
    UnkJoinedNamedObject_l136f38* self = static_cast<UnkJoinedNamedObject_l136f38*>(obj);
    if (self->field_0x8.data == &g_string_pool->empty) {
        self->joined = self->field_0x10;
        return;
    }
    self->joined.ReleaseAndTake(CStrId(IdString(self->field_0x8) + "|" + IdString(self->field_0x10), true));
}
