// Unit 2577 (CSubAreaManager::CTunableSubAreaManager): sets the nine sub-area group prefixes and builds each
// group's name from its prefix and "_".
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkTU2577.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::global::StrIdBase;

static inline CStrId& Prefix(u64 i) {
    return static_cast<CStrId&>(g_unk_71729da9f0[i]);
}

static inline CStrId& GroupName(u64 i) {
    return static_cast<CStrId&>(g_unk_71729daa38[i]);
}

// An id's string, counting the read.
static inline const CRntString* ReadText(const CStrId& id) {
    ++id.data->reads;
    return &id.data->String();
}

void fn_7100ee1840() {
    Prefix(0).ReleaseAndTake(CStrId());
    Prefix(1).ReleaseAndTake(CStrId("lg_GLOBAL", true));
    Prefix(2).ReleaseAndTake(CStrId("ssg_GLOBAL", true));
    Prefix(3).ReleaseAndTake(CStrId("sg_SubArea_NO_SUBAREA_RUNTIME", true));
    Prefix(4).ReleaseAndTake(CStrId("eg_GLOBAL", true));
    Prefix(5).ReleaseAndTake(CStrId("bg_SubArea_", true));
    Prefix(6).ReleaseAndTake(CStrId());
    Prefix(7).ReleaseAndTake(CStrId());
    Prefix(8).ReleaseAndTake(CStrId());

    for (u64 i = 0; i < 9; ++i) {
        static const CStrId s_separator("_", true);
        GroupName(i).ReleaseAndTake(CStrId(CRntString_Concat(ReadText(Prefix(i)), ReadText(s_separator)), true));
    }
}
