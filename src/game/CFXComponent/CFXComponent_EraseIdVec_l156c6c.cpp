// CFXComponent's unit (2712): erases one element of an array of vectors of 16-byte entries (an 8-byte value
// and a string id) with a string id per element alongside: the element is freed and the last one moved into
// its place. Returns the element's slot. CTunableMinimapManager's fn_7100eb19d8 is the same with the id
// first in each entry.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

// An 8-byte value and a string id.
struct UnkValueId_l156c6c {
    u64 value;
    base::UnkStrIdMember id;
};
using UnkValueIdVec_l156c6c = base::global::CRntVector<UnkValueId_l156c6c>;

struct UnkValueIdVecArray_l156c6c {
    UnkValueIdVec_l156c6c* records;
    base::global::CStrId* ids;
    u32 count;
    u32 capacity;
};

void* fn_7101156c6c(char* array, void* it) {
    UnkValueIdVecArray_l156c6c* self = reinterpret_cast<UnkValueIdVecArray_l156c6c*>(array);
    u32 index = static_cast<UnkValueIdVec_l156c6c*>(it) - self->records;
    self->records[index].Free();
    self->ids[index].~CStrId();
    if (self->count - 1 != index) {
        new (&self->records[index])
            UnkValueIdVec_l156c6c(static_cast<UnkValueIdVec_l156c6c&&>(self->records[self->count - 1]));
        self->records[self->count - 1].Free();
        base::global::CStrId::MoveConstruct(&self->ids[index], self->ids[self->count - 1]);
        self->ids[self->count - 1].~CStrId();
    }
    --self->count;
    return &self->records[index];
}
