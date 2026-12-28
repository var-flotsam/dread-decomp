// Unit 426: asks the resource manager (virtual slot 2) for the resource two ids name and returns a
// new counted handle to it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkResourceHandle.h"
#include "game/UnkResourceManager.h"
#include "game/UnkTU426.h"
#include "types.h"

// Points dst at src's resource: counts the new reference, drops the old one.
inline void AssignHandle(UnkResourceHandle& dst, const UnkResourceHandle& src) {
    if (dst.ptr != src.ptr) {
        base::core::CAsset* p = src.ptr;
        if (p)
            ++p->ref_count;
        base::core::CAsset* old = dst.ptr;
        if (old && --old->ref_count == 0)
            fn_710001737c(old);
        dst.ptr = p;
    }
}

UnkResourceHandle fn_71002f7048(UnkResourceManager* manager, const UnkStrIdPathPair& ids) {
    UnkResourceHandle found = manager->Find(ids, 5, nullptr);
    UnkResourceHandle res{nullptr};
    AssignHandle(res, found);
    return res;
}
