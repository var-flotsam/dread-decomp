// Unit 395 (hint base::reflection): moves a 16-byte entry into a growable array at an index, shifting the later
// entries up.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CRntVectorInsertElement.h"
#include "types.h"

struct UnkEntryWords_l2cc188 {
    u64 field_0x0;
    u64 field_0x8;
};

struct UnkEntry_l2cc188 {
    UnkEntryWords_l2cc188 words;

    UnkEntry_l2cc188(UnkEntry_l2cc188&& other) : words(other.words) {}
};

using base::global::CRntVector;
using base::global::InsertElement;

void fn_71002cc188(CRntVector<UnkEntry_l2cc188>* self, UnkEntry_l2cc188&& value, u32 index) {
    InsertElement(self, static_cast<UnkEntry_l2cc188&&>(value), index);
}
