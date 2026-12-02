// Unit 83: erase the string id an element pointer names from an id array, later ids moved down,
// and return the pointer to the element now at that position. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

CStrId* fn_71000ce604(CRntVector<CStrId>* self, CStrId* it) {
    u32 index = it - self->data;
    if (index < self->count) {
        self->data[index].~CStrId();
        for (u32 i = index; i < self->count - 1; ++i) {
            CStrId::MoveConstruct(self->data + i, *(self->data + i + 1));
            (self->data + i + 1)->~CStrId();
        }
        self->count = self->count - 1;
    }
    return self->data + index;
}
