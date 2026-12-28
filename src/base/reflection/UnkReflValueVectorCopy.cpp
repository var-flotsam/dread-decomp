// From unit 72 of tools/tu_map.py (base::reflection::CClass's unit): the copy constructor of an
// array of reflected values (base::global::CRntVector of UnkReflValue): the other's settings, room for its
// capacity (the values moved with fn_71000a179c and destroyed with fn_71000a1c60, as the array's
// reallocation does), then each value appended with fn_7100095e98 (fn_7100095acc).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkReflValueElem_7100095acc.h"
#include "base/global/CRntVector.h"
#include "base/reflection.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::UnkReflValue;

using UnkReflValueVector_7100095acc = base::global::CRntVector<UnkReflValueElem_7100095acc>;

void fn_7100095e98(UnkReflValueVector_7100095acc* self, const UnkReflValueElem_7100095acc* value);

void fn_7100095acc(UnkReflValueVector_7100095acc* self, const UnkReflValueVector_7100095acc* other) {
    self->data = nullptr;
    self->count = 0;
    self->capacity = 0;
    self->step = other->step;
    self->grow_on_access = other->grow_on_access;
    self->flags = other->flags;
    self->allocator = other->allocator;
    self->Reserve(other->capacity);
    for (const UnkReflValueElem_7100095acc *p = other->data, *end = p + other->count; p != end; ++p)
        fn_7100095e98(self, p);
}
