// Unit 2640: the reflected End of an array of 0x78-byte records that each hold an array of file-path records and
// an array of words. Assigning the iterator resets an owned (index, record) pair through the out-of-line pair
// destructor, while the temporary's destructor has it inlined.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkRecord78_l0025e8.h"
#include "game/UnkRecordIter_l0025e8.h"

void fn_71010025e8(const base::global::CRntVector<UnkRecord78_l0025e8>* v, UnkRecordIter_l0025e8* out) {
    *out = UnkRecordIter_l0025e8(v->count, v->data + v->count);
}
