// From unit 25 of tools/tu_map.py (0x7100018a44-0x710001f9ac): the copy assignment of a reflected
// iterator value (base/UnkCollectionIter.h) with a u32 index and an element of a string id and a
// file-path id. The member types have external linkage: in an
// anonymous namespace the path id's loads come out in the other order.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkPair_l01a39c.h"
#include "types.h"

struct UnkUnit25IdPath {
    base::global::CStrId id;
    UnkPairPath_l01a39c path;
};

void* fn_710001d498(void* dst, const void* src) {
    using V = base::UnkIterValue<UnkUnit25IdPath, u32>;
    return &(*static_cast<V*>(dst) = *static_cast<const V*>(src));
}
