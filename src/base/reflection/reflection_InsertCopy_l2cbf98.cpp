// Unit 395 (hint base::reflection): puts a copied 16-byte entry into a growable array at an index, shifting the
// later entries up.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CRntVectorInsertElement.h"
#include "types.h"

struct UnkEntryWords_l2cbf98 {
    u64 field_0x0;
    u64 field_0x8;
};

struct UnkEntry_l2cbf98 {
    UnkEntryWords_l2cbf98 words;

    UnkEntry_l2cbf98(const UnkEntry_l2cbf98& other) : words(other.words) {}
    UnkEntry_l2cbf98(UnkEntry_l2cbf98&& other) : words(other.words) {}
};

using base::global::CRntVector;
using base::global::InsertElement;

void fn_71002cbf98(CRntVector<UnkEntry_l2cbf98>* self, const UnkEntry_l2cbf98& value, u32 index) {
    InsertElement(self, value, index);
}
