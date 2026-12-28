// From unit 1115 of tools/tu_map.py (0x71006f8120-0x71006fbadc, no reflected class): the copy of an
// array of arrays.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkInnerVec.h"
#include "types.h"

typedef base::global::CRntVector<UnkInnerVec> UnkOuterVec;

// Appends a copy of an inner array.
void fn_710056041c(UnkOuterVec* self, const UnkInnerVec* value);

// Copy-constructs `self` from `other`: the same settings and allocator, the capacity reserved up
// front, then each inner array appended.
void CopyConstructNestedRntVector(UnkOuterVec* self, const UnkOuterVec* other) {
    self->data = nullptr;
    self->count = 0;
    self->capacity = 0;
    self->step = other->step;
    self->grow_on_access = other->grow_on_access;
    self->flags = other->flags;
    self->allocator = other->allocator;
    self->Reserve(other->capacity);
    for (const UnkInnerVec *p = other->data, *end = p + other->count; p != end; ++p)
        fn_710056041c(self, p);
}
