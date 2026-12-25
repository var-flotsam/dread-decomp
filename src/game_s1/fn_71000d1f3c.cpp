// Vector and iterator helpers of the reflection collection types for other element and index
// types: End for 2-byte, 1-byte and 12-byte elements (as in fn_7100b0d608: fn_71000d1f3c, fn_71000e1e84;
// fn_71000cc60c, fn_71001205d0), Insert of
// a 2-byte element (as in fn_7100b844f8: fn_71000d19c4, fn_71000d1b74), and by-value equality of
// cached iterator values with 64-bit indices (as in fn_7101070418: fn_71001f1c04, fn_71001f1ef4), and a
// byte array copy constructor (fn_71000e1848).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/global/CRntVector.h"
#include "game/UnkElem_0xc.h"
#include "types.h"

using base::UnkCollectionIter;
using base::UnkIterValue;
using base::global::CRntVector;

struct UnkElem_0x2 {
    u8 data[2];
};

struct UnkWord64 {
    u64 value;

    bool operator==(const UnkWord64& other) const { return value == other.value; }
};

void fn_71000d1f3c(const CRntVector<u16>* v, UnkCollectionIter<u16>* out) { base::refl_End(v, out); }

void fn_71000e1e84(const CRntVector<u8>* v, UnkCollectionIter<u8>* out) { base::refl_End(v, out); }

void fn_71000cc60c(const CRntVector<UnkElem_0xc>* v, UnkCollectionIter<UnkElem_0xc>* out) { base::refl_End(v, out); }

void fn_71001205d0(const CRntVector<UnkElem_0xc>* v, UnkCollectionIter<UnkElem_0xc>* out) { base::refl_End(v, out); }

__attribute__((flatten)) void fn_71000d19c4(CRntVector<UnkElem_0x2>* v, UnkElem_0x2&& value, u32 index) {
    v->Insert(static_cast<UnkElem_0x2&&>(value), index);
}

__attribute__((flatten)) void fn_71000d1b74(CRntVector<UnkElem_0x2>* v, UnkElem_0x2&& value, u32 index) {
    v->Insert(static_cast<UnkElem_0x2&&>(value), index);
}

bool fn_71001f1c04(const UnkIterValue<UnkWord64, u64>& a, const UnkIterValue<UnkWord64, u64>& b) {
    return base::refl_IterValueEqualByValue(a, b);
}

bool fn_71001f1ef4(const UnkIterValue<UnkWord64, u64>& a, const UnkIterValue<UnkWord64, u64>& b) {
    return base::refl_IterValueEqualByValue(a, b);
}

// base::global::CRntVector's copy constructor for bytes: the source's capacity is reserved, then its
// elements copied with memcpy (as the generated fn_7100adb380 does for words): fn_71000e1848.
void fn_71000e1848(CRntVector<u8>* self, const CRntVector<u8>* other) {
    self->data = nullptr;
    self->count = 0;
    self->capacity = 0;
    self->step = other->step;
    self->grow_on_access = other->grow_on_access;
    self->flags = other->flags;
    self->allocator = other->allocator;
    self->Reserve(other->capacity);
    __builtin_memcpy(self->data, other->data, other->count);
    self->count = other->count;
}
