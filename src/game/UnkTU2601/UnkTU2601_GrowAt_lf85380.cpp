// Unit 2601: the element at an index of an array of {vtable, string id, 16-byte value} elements
// (0x7101cab400's class), growing the array up to it with value-initialised elements when growing is
// allowed: CRntVector::GrowAt for these elements.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "UnkClone.h"
#include "base/UnkCloneHelpers.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkIdValueVecSize_b43a3.h"
#include "game/UnkTU2601.h"
#include "types.h"

template <char* Vtable>
struct UnkIdValueVecTag_b43a3;

template <char* Vtable>
using UnkIdValueVecElem_b43a3 = base::UnkIdValueElem<UnkIdValueVecTag_b43a3<Vtable>,
                                                     UnkCloneElem<UnkIdValueVecTag_b43a3<Vtable>, UnkIdValueVecSize_b43a3<Vtable>::value>>;
template <char* Vtable>
using UnkIdValueVec_b43a3 = base::global::CRntVector<UnkIdValueVecElem_b43a3<Vtable>>;

void fn_7100f849d0(UnkIdValueVec_b43a3<g_unk_7101cab400>* v, const UnkIdValueVecElem_b43a3<g_unk_7101cab400>& x);

template <>
struct base::UnkIdValueTraits<UnkIdValueVecTag_b43a3<g_unk_7101cab400>> {
    static char* vtable() { return g_unk_7101cab400; }
    static void push_back(UnkIdValueVec_b43a3<g_unk_7101cab400>* v, const UnkIdValueVecElem_b43a3<g_unk_7101cab400>& x) {
        fn_7100f849d0(v, x);
    }
};

// A new element as its constructors build it: the base class's vtable and the pool's empty string,
// then the class's own vtable.
struct UnkIdValueNew_lf85380 {
    char* vtable;
    base::global::StringPoolEntry* id;
    struct Value {
        u64 field_0x10;
        u32 field_0x18;
        u32 field_0x1c;
    } value;

    UnkIdValueNew_lf85380() : vtable(g_unk_7101cab1f8 + 0x10), id(nullptr), value() {
        if (!g_string_pool)
            base::global::EnsureStringPool();
        id = &g_string_pool->empty;
        vtable = g_unk_7101cab400 + 0x10;
        value.field_0x1c = 0;
    }
};
static_assert(sizeof(UnkIdValueNew_lf85380) == sizeof(UnkIdValueVecElem_b43a3<g_unk_7101cab400>), "element size");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
UnkIdValueVecElem_b43a3<g_unk_7101cab400>* fn_7100f85380(UnkIdValueVec_b43a3<g_unk_7101cab400>* self, u32 index) {
    if (self->grow_on_access && self->count <= index) {
        // First to the next multiple of the step, then to exactly index + 1 elements.
        u32 cap = self->capacity;
        if (cap <= index && self->step != 0) {
            u32 grown = (index / self->step + 1) * self->step;
            if (cap < grown) {
                base::refl_IdValueMoveTo(self, grown);
                cap = grown;
            }
        }
        u32 n = index + 1;
        if (cap < n)
            base::refl_IdValueMoveTo(self, n);
        for (u32 i = self->count; i < n; ++i)
            new (&self->data[i]) UnkIdValueNew_lf85380();
        self->count = n;
    }
    return &self->data[index];
}
