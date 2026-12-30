// build-flags: debug-info
// CShotManager::CTunableShotManager unit: move constructors of two iterator values (64-bit index)
// whose 0x40-byte element is moved out of line.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/UnkMovedElem.h"
#include "types.h"

void fn_7100edb95c(void* self, void* other);

void fn_7100edc6ac(void* dst, const void* src) {
    base::refl_IterValueMove<UnkMovedElem<fn_7100edb95c, 0x40>, u64>(dst, src);
}

void fn_7100edc93c(void* dst, const void* src) {
    base::refl_IterValueMove<UnkMovedElem<fn_7100edb95c, 0x40>, u64>(dst, src);
}
