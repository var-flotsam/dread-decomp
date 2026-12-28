// GUI::CTrackSet unit: fn_7100b87a30 returns the index of the name among three static string ids
// (compared by key, counting each read of an id's text), or 0x7fffffff.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkStaticStrId.h"
#include "base/global/CRntString.h"
#include "types.h"

extern base::UnkStaticId g_unk_7172768960[3];

inline const base::global::CRntString& ReadString_lb87a30(const base::UnkStaticId& id) {
    ++id.data->reads;
    return id.data->string;
}

s32 fn_7100b87a30(const base::global::CRntString* name) {
    s32 index = 0x7fffffff;
    for (s32 i = 0; i < 3 && index == 0x7fffffff; ++i) {
        const base::global::CRntString& candidate = ReadString_lb87a30(g_unk_7172768960[i]);
        if (name->key == candidate.key)
            index = i;
    }
    return index;
}
