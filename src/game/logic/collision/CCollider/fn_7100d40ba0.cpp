// The reflected collection functions Begin, End and Erase of arrays of reference-counted pointers
// (base::refl_Begin/refl_End; the iterator's cached value releases an owned pointer), and the
// move constructor of an iterator value over a map of such pointers keyed by string ids.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/UnkArray_untyped.h"
#include "game/UnkPlainVector.h"
#include "game/UnkRefObjectId.h"
#include "game_s2/UnkRefObject.h"
#include "game_s2/UnkRefPtr.h"
#include "types.h"

using UnkRefPtrIter = base::UnkCollectionIter<UnkRefPtr>;

void fn_7100d40ba0(const base::global::CRntVector<UnkRefPtr>* v, UnkRefPtrIter* out) { *out = UnkRefPtrIter(0, v->data); }
void fn_7100d40cc8(const base::global::CRntVector<UnkRefPtr>* v, UnkRefPtrIter* out) { *out = UnkRefPtrIter(v->count, v->data + v->count); }
void fn_7100d84af8(const base::global::CRntVector<UnkRefPtr>* v, UnkRefPtrIter* out) { *out = UnkRefPtrIter(0, v->data); }
void fn_7100d84c20(const base::global::CRntVector<UnkRefPtr>* v, UnkRefPtrIter* out) { *out = UnkRefPtrIter(v->count, v->data + v->count); }

// Erase (base::refl_Erase, with CRntVector::EraseAt inlined): the pointers after `index` move down one by one.
static inline void EraseAt(base::global::CRntVector<UnkRefPtr>* v, u32 index) {
    if (index < v->count) {
        v->data[index].~UnkRefPtr();
        for (u32 i = index; i < v->count - 1; ++i) {
            UnkRefPtr* next = &v->data[i] + 1;
            new (next - 1) UnkRefPtr(*next);
            (&v->data[i] + 1)->~UnkRefPtr();
        }
        v->count = v->count - 1;
    }
}

// The index is taken again from the element's address and the array's, held without a type.
static inline void Erase(base::global::CRntVector<UnkRefPtr>* v, const UnkRefPtrIter* it) {
    const u8* begin = static_cast<const u8*>(reinterpret_cast<const UnkArray*>(v)->data);
    const UnkRefPtr* element = reinterpret_cast<const UnkRefPtr*>(begin) + it->index;
    EraseAt(v, static_cast<u32>((reinterpret_cast<const u8*>(element) - begin) / sizeof(UnkRefPtr)));
}

void fn_7100d3ff6c(base::global::CRntVector<UnkRefPtr>* v, const UnkRefPtrIter* it) { Erase(v, it); }
void fn_7100d83fd8(base::global::CRntVector<UnkRefPtr>* v, const UnkRefPtrIter* it) { Erase(v, it); }

using UnkPlainVectorIter = base::UnkCollectionIter<UnkPlainVector>;

void fn_7100d44810(const base::global::CRntVector<UnkPlainVector>* v, UnkPlainVectorIter* out) {
    *out = UnkPlainVectorIter(0, v->data);
}
void fn_7100d4492c(const base::global::CRntVector<UnkPlainVector>* v, UnkPlainVectorIter* out) {
    *out = UnkPlainVectorIter(v->count, v->data + v->count);
}

// The move constructor of an iterator value over a keyed map of such pointers.
using UnkKeyedRefPtrValue = base::UnkIterValue<UnkRefPtr, UnkMovedStrId>;

// (base::UnkIterValue's move constructor, inlined.)
static inline void Move(UnkKeyedRefPtrValue* self, UnkKeyedRefPtrValue* other) {
    using Pair = UnkKeyedRefPtrValue::Value;
    self->state = 0;
    if (other->state == 1) {
        self->state = 1;
        new (&self->value) Pair(static_cast<Pair&&>(other->value));
    } else if (other->state == 2) {
        self->state = 1;
        UnkKeyedRefPtrValue::Ref r = other->ref;
        new (&self->value) Pair{static_cast<UnkMovedStrId&&>(*const_cast<UnkMovedStrId*>(r.index)),
                                static_cast<UnkRefPtr&&>(*r.element)};
    }
}

void fn_7100d410b4(UnkKeyedRefPtrValue* self, UnkKeyedRefPtrValue* other) { Move(self, other); }
void fn_7100d41564(UnkKeyedRefPtrValue* self, UnkKeyedRefPtrValue* other) { Move(self, other); }

static inline u64 IdOf(const UnkRefPtr& p) {
    return p.ptr ? static_cast<UnkRefObjectId*>(p.ptr)->field_0x10 : 0;
}

static inline bool Equal(const UnkKeyedRefPtrValue* a, const UnkKeyedRefPtrValue* b) {
    const UnkMovedStrId* ka = a->state == 2 ? a->ref.index : &a->value.index;
    const UnkMovedStrId* kb = b->state == 2 ? b->ref.index : &b->value.index;
    if (ka->data != kb->data)
        return false;
    const UnkRefPtr* x = a->state == 2 ? a->ref.element : &a->value.element;
    const UnkRefPtr* y = b->state == 2 ? b->ref.element : &b->value.element;
    u64 id = IdOf(*y);
    return IdOf(*x) == id;
}

bool fn_7100d40df8(const UnkKeyedRefPtrValue* a, const UnkKeyedRefPtrValue* b) { return Equal(a, b); }
bool fn_7100d413d0(const UnkKeyedRefPtrValue* a, const UnkKeyedRefPtrValue* b) { return Equal(a, b); }
