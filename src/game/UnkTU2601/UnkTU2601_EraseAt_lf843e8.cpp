// Unit 2601: erases the entry an index iterator names from an array of {vtable, string id, 16-byte value}
// elements: destroy it, then copy each later entry down one and destroy the copied-from one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "UnkClone.h"
#include "base/UnkCloneHelpers.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU2601.h"
#include "types.h"

template <char* Vtable, u64 Size>
struct UnkIdValueEraseTag_lf843e8;

template <char* Vtable, u64 Size>
struct base::UnkIdValueTraits<UnkIdValueEraseTag_lf843e8<Vtable, Size>> {
    static char* vtable() { return Vtable; }
};

template <char* Vtable, u64 Size>
using UnkIdValueEraseElem_lf843e8 =
    base::UnkIdValueElem<UnkIdValueEraseTag_lf843e8<Vtable, Size>, UnkCloneElem<UnkIdValueEraseTag_lf843e8<Vtable, Size>, Size>>;

template <char* Vtable, u64 Size>
using UnkIdValueEraseVec_lf843e8 = base::global::CRntVector<UnkIdValueEraseElem_lf843e8<Vtable, Size>>;

template <char* Vtable, u64 Size>
static inline void IdValueEraseAt_lf843e8(UnkIdValueEraseVec_lf843e8<Vtable, Size>* self, const u32* it) {
    using T = UnkIdValueEraseElem_lf843e8<Vtable, Size>;
    T* base = reinterpret_cast<T*>(self);
    u64 offset = (u64)*it * sizeof(T);
    T* p = reinterpret_cast<T*>(reinterpret_cast<char*>(base) + offset);
    u32 index = (u32)(p - base);
    if (index >= self->count)
        return;
    self->data[index].Destroy();
    for (u32 i = index; i < self->count - 1; ++i) {
        T* src = &self->data[i] + 1;
        new (src - 1) T(*src);
        (&self->data[i] + 1)->Destroy();
    }
    self->count = self->count - 1;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100f843e8(UnkIdValueEraseVec_lf843e8<g_unk_7101cab400, 16>* self, const u32* it) {
    IdValueEraseAt_lf843e8<g_unk_7101cab400, 16>(self, it);
}
