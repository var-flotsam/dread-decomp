// CShotManager::CTunableShotManager unit: the copy constructor of an array of eight file-path ids. Each id is
// built empty, then copied in place with an added reference.
// Inferred names, layouts and comments are unchecked unless marked.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkPathIdArray8_ledb95c {
    CFilePathStrId ids[8];

    UnkPathIdArray8_ledb95c(const UnkPathIdArray8_ledb95c& other);  // fn_7100edb95c
};

UnkPathIdArray8_ledb95c::UnkPathIdArray8_ledb95c(const UnkPathIdArray8_ledb95c& other) {
    for (int i = 0; i < 8; ++i)
        new (&ids[i]) CFilePathStrId(other.ids[i]);
}
