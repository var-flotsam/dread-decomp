// Unit 1629 (hint base::reflection): puts a copy of a 0x80-byte object into an array of them at an index, moving
// the later ones up one place.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CRntVectorInsertElement.h"
#include "game/UnkTU1629.h"
#include "types.h"

void fn_7100acfb14(void*, const void*);

struct UnkObject_lad24d0 {
    u64 unk_0x0[0x10];

    UnkObject_lad24d0(UnkObject_lad24d0&& other) { fn_7100acf988(this, &other); }
    UnkObject_lad24d0(const UnkObject_lad24d0& other) { fn_7100acfb14(this, &other); }
    ~UnkObject_lad24d0() { fn_7100ad04c4(this); }
};
static_assert(sizeof(UnkObject_lad24d0) == 0x80, "UnkObject_lad24d0 layout");

using base::global::CRntVector;
using base::global::InsertElement;

void fn_7100ad24d0(CRntVector<UnkObject_lad24d0>* self, const UnkObject_lad24d0& value, u32 index) {
    InsertElement(self, value, index);
}
