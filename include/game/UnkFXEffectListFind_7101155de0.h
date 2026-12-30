#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/StringPool.h"
#include "game/UnkFXEffectList_l153c6c.h"
#include "types.h"

// The entry whose key has this hash, the end of the list when there is none.
inline UnkFXEffectEntry_l153c6c* FindByHash(UnkFXEffectList_l153c6c& list, u64 hash) {
    for (u64 i = 0; i < list.count; ++i)
        if (static_cast<base::global::StringPoolEntry*>(list.keys[i])->Key() == hash)
            return &list.values[i];
    return list.end();
}

// The same, null when there is none.
inline UnkFXEffectEntry_l153c6c* GetByHash(UnkFXEffectList_l153c6c& list, u64 hash) {
    UnkFXEffectEntry_l153c6c* p = FindByHash(list, hash);
    return p == list.end() ? nullptr : p;
}
