// Unit 2599 (hint 'CEnvironmentData::SFogTransition'): erase slot of a base::global::CRntVector of polymorphic
// {vtable, string id, 24-byte value} elements: destroy the entry an index iterator names, then copy each later
// entry down one and destroy the copied-from one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "UnkClone.h"
#include "base/UnkCloneHelpers.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU2599.h"
#include "types.h"

template <char* Vtable, u64 Size>
struct UnkIdValueEraseTag_lf6de90;

template <char* Vtable, u64 Size>
struct base::UnkIdValueTraits<UnkIdValueEraseTag_lf6de90<Vtable, Size>> {
    static char* vtable() { return Vtable; }
};

template <char* Vtable, u64 Size>
using UnkIdValueEraseElem_lf6de90 =
    base::UnkIdValueElem<UnkIdValueEraseTag_lf6de90<Vtable, Size>, UnkCloneElem<UnkIdValueEraseTag_lf6de90<Vtable, Size>, Size>>;

template <char* Vtable, u64 Size>
using UnkIdValueEraseVec_lf6de90 = base::global::CRntVector<UnkIdValueEraseElem_lf6de90<Vtable, Size>>;

template <char* Vtable, u64 Size>
static inline void IdValueEraseAt_lf6de90(UnkIdValueEraseVec_lf6de90<Vtable, Size>* self, u32 index) {
    using T = UnkIdValueEraseElem_lf6de90<Vtable, Size>;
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

// The array as reflection passes it, of no known type.
struct UnkFogArray_lf6de90;

void fn_7100f6de90(UnkFogArray_lf6de90* self, const u32* it) {
    using T = UnkIdValueEraseElem_lf6de90<g_unk_7101cab338, 24>;
    T* base = reinterpret_cast<T*>(self);
    u64 offset = (u64)*it * sizeof(T);
    T* p = reinterpret_cast<T*>(reinterpret_cast<char*>(base) + offset);
    IdValueEraseAt_lf6de90(reinterpret_cast<UnkIdValueEraseVec_lf6de90<g_unk_7101cab338, 24>*>(self),
                           (u32)(p - base));
}
