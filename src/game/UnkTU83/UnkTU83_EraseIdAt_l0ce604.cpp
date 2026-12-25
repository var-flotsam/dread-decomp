// Unit 83: erases the string id an element pointer names from an id array, later ids moved down,
// and returns the pointer to the element now at that position.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

// Releases the id at `index` and moves the later ones down.
static inline void EraseId(CRntVector<CStrId>& ids, u32 index) {
    ids.data[index].~CStrId();
    for (u32 i = index; i < ids.count - 1; ++i) {
        CStrId::MoveConstruct(ids.data + i, *(ids.data + i + 1));
        (ids.data + i + 1)->~CStrId();
    }
    ids.count = ids.count - 1;
}

CStrId* fn_71000ce604(CRntVector<CStrId>* self, CStrId* it) {
    u32 index = it - self->data;
    if (index < self->count) {
        EraseId(*self, index);
    }
    return self->data + index;
}
