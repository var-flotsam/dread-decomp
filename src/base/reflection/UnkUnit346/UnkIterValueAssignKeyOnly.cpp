// From unit 346 of tools/tu_map.py: two copy assignments of reflected iterator values
// (base/UnkCollectionIter.h) whose element's assignment does nothing, so only the index is
// copied: a u64 index with a 0xc8-byte element (fn_7100260c50) and a string-id key with a
// 0x60-byte element (fn_710025f084).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/UnkUnassignedElem.h"
#include "base/global/CStrId.h"
#include "types.h"

namespace {
}  // namespace

void* fn_7100260c50(void* dst, const void* src) {
    using V = base::UnkIterValue<UnkUnassignedElem<0xc8>, u64>;
    return &(*static_cast<V*>(dst) = *static_cast<const V*>(src));
}
void* fn_710025f084(void* dst, const void* src) {
    using V = base::UnkIterValue<UnkUnassignedElem<0x60>, base::global::CStrId>;
    return &(*static_cast<V*>(dst) = *static_cast<const V*>(src));
}
