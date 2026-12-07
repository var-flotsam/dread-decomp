// Unit 2599 (hint 'CEnvironmentData::SFogTransition'): erase slot of a base::global::CRntVector of polymorphic
// {vtable, string id, 24-byte value} elements: destroy the entry an index iterator names, then copy each later
// entry down one and destroy the copied-from one. Names and layouts are placeholders.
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
static inline void IdValueEraseAt_lf6de90(UnkIdValueEraseVec_lf6de90<Vtable, Size>* self, const u32* it) {
    using T = UnkIdValueEraseElem_lf6de90<Vtable, Size>;
    T* base = reinterpret_cast<T*>(self);
    u64 offset = (u64)*it * sizeof(T);
    T* p = reinterpret_cast<T*>(reinterpret_cast<char*>(base) + offset);
    u32 index = (u32)((reinterpret_cast<char*>(p) - reinterpret_cast<char*>(base)) / (s64)sizeof(T));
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

void fn_7100f6de90(UnkIdValueEraseVec_lf6de90<g_unk_7101cab338, 24>* self, const u32* it) {
    IdValueEraseAt_lf6de90<g_unk_7101cab338, 24>(self, it);
}
