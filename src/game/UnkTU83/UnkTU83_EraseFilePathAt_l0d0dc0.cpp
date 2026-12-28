// Unit 83: erases the file path id an element pointer names from an id array, later ids moved down,
// and returns the pointer to the element now at that position.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntVector;

// Releases the id at `index` and moves the later ones down.
static inline void EraseId(CRntVector<CFilePathStrId>& ids, u32 index) {
    ids.data[index].~CFilePathStrId();
    for (u32 i = index; i < ids.count - 1; ++i) {
        CFilePathStrId::MoveConstruct(ids.data + i, *(ids.data + i + 1));
        (ids.data + i + 1)->~CFilePathStrId();
    }
    ids.count = ids.count - 1;
}

CFilePathStrId* fn_71000d0dc0(CRntVector<CFilePathStrId>* self, CFilePathStrId* it) {
    u32 index = it - self->data;
    if (index < self->count) {
        EraseId(*self, index);
    }
    return self->data + index;
}
