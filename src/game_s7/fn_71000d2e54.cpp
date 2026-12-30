// Copies of fn_7100adbb44 (src/game_aca57c/fn_7100ad2800.cpp), which the binary
// repeats at other addresses: fn_71000d2e54, fn_71000d4c68, fn_7100a35b54, fn_7100a36a34.
// The reflected End of an array of words.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "types.h"

// The End of an array of words.
using UnkWordIter = base::UnkCollectionIter<u32>;

void fn_71000d2e54(const base::global::CRntVector<u32>* v, UnkWordIter* out) { *out = UnkWordIter(v->count, v->data + v->count); }

void fn_71000d4c68(const base::global::CRntVector<u32>* v, UnkWordIter* out) { *out = UnkWordIter(v->count, v->data + v->count); }

void fn_7100a35b54(const base::global::CRntVector<u32>* v, UnkWordIter* out) { *out = UnkWordIter(v->count, v->data + v->count); }

void fn_7100a36a34(const base::global::CRntVector<u32>* v, UnkWordIter* out) { *out = UnkWordIter(v->count, v->data + v->count); }
