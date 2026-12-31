// The reflected End (and an Erase) of arrays whose elements' destructor is out of line
// (0x80-byte elements destroyed by fn_7100ad04c4 and moved by fn_7100acf988, 0x40-byte ones
// destroyed by fn_7100c8a490, 0xa0-byte ones by fn_7100c886c0), and of an array of words.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "game/UnkArray_untyped.h"
#include "game/UnkTU1629.h"
#include "game/UnkTU2200.h"
#include "types.h"

template <u32 Size, void (*Destroy)(void*), void (*Move)(void*, void*) = nullptr>
struct UnkOutOfLineElement {
    u64 unk_0x0[Size / 8];

    UnkOutOfLineElement(UnkOutOfLineElement&& other) { Move(this, &other); }
    ~UnkOutOfLineElement() { Destroy(this); }
};

using UnkElement80 = UnkOutOfLineElement<0x80, fn_7100ad04c4, fn_7100acf988>;
using UnkElement40 = UnkOutOfLineElement<0x40, fn_7100c8a490>;
using UnkElementA0 = UnkOutOfLineElement<0xa0, fn_7100c886c0>;

using UnkElement80Iter = base::UnkCollectionIter<UnkElement80>;
using UnkElement40Iter = base::UnkCollectionIter<UnkElement40>;
using UnkElementA0Iter = base::UnkCollectionIter<UnkElementA0>;

void fn_7100ad2800(const base::global::CRntVector<UnkElement80>* v, UnkElement80Iter* out) {
    *out = UnkElement80Iter(v->count, v->data + v->count);
}
void fn_7100c92a28(const base::global::CRntVector<UnkElement40>* v, UnkElement40Iter* out) {
    *out = UnkElement40Iter(v->count, v->data + v->count);
}
void fn_7100c8f61c(const base::global::CRntVector<UnkElementA0>* v, UnkElementA0Iter* out) {
    *out = UnkElementA0Iter(v->count, v->data + v->count);
}

// Erase: destroys the element at the index and moves the later ones down.
template <class T>
static inline void EraseAt(base::global::CRntVector<T>* v, u32 index) {
    if (index >= v->count)
        return;
    v->data[index].~T();
    for (u64 i = index; i < v->count - 1; ++i) {
        T* src = &v->data[i] + 1;
        new (src - 1) T(static_cast<T&&>(*src));
        (&v->data[i] + 1)->~T();
    }
    v->count = v->count - 1;
}

// The index is taken again from the element's address and the array's, held without a type.
void fn_7100ad1d40(base::global::CRntVector<UnkElement80>* v, const UnkElement80Iter* it) {
    const u8* begin = static_cast<const u8*>(reinterpret_cast<const UnkArray*>(v)->data);
    const UnkElement80* element = reinterpret_cast<const UnkElement80*>(begin) + it->index;
    EraseAt(v, static_cast<u32>((reinterpret_cast<const u8*>(element) - begin) / sizeof(UnkElement80)));
}

// The End of an array of words.
using UnkWordIter = base::UnkCollectionIter<u32>;

void fn_7100adbb44(const base::global::CRntVector<u32>* v, UnkWordIter* out) { *out = UnkWordIter(v->count, v->data + v->count); }
void fn_7100eb2c10(const base::global::CRntVector<u32>* v, UnkWordIter* out) { *out = UnkWordIter(v->count, v->data + v->count); }
