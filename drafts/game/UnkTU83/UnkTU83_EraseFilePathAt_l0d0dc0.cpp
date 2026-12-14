// Unit 83: erase the file path id an element pointer names from an id array, later ids moved down,
// and return the pointer to the element now at that position. Names and layouts are placeholders.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntVector;

CFilePathStrId* fn_71000d0dc0(CRntVector<CFilePathStrId>* self, CFilePathStrId* it) {
    u32 index = it - self->data;
    if (index < self->count) {
        self->data[index].~CFilePathStrId();
        for (u32 i = index; i < self->count - 1; ++i) {
            CFilePathStrId::MoveConstruct(self->data + i, *(self->data + i + 1));
            (self->data + i + 1)->~CFilePathStrId();
        }
        self->count = self->count - 1;
    }
    return self->data + index;
}
