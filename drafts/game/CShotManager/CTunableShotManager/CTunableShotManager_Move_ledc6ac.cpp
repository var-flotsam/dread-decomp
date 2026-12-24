// CShotManager::CTunableShotManager unit: move constructor of an iterator value (64-bit index)
// whose 0x40-byte element is moved out of line. Inferred names, layouts and comments are unchecked unless marked.
#include "base/UnkCollectionIter.h"
#include "types.h"

void fn_7100edb95c(void* self, void* other);

template <void (*Move)(void*, void*), u64 Size>
struct UnkMovedElem_edc6ac {
    u64 words[Size / 8];

    inline UnkMovedElem_edc6ac(UnkMovedElem_edc6ac&& other) { Move(this, &other); }
};

void fn_7100edc6ac(void* dst, const void* src) {
    base::refl_IterValueMove<UnkMovedElem_edc6ac<fn_7100edb95c, 0x40>, u64>(dst, src);
}
