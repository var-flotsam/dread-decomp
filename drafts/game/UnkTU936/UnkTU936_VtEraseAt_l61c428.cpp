// UnkTU936: reflected collection erase slot over a base::global::CRntVector of 0x20-byte polymorphic
// {vtable, string id, 16-byte value} elements: destroy the entry an index iterator names through its vtable,
// then copy each later entry down one and destroy the copied-from one. Names and layouts are placeholders.
#include <new>

#include "UnkClone.h"
#include "base/UnkCloneHelpers.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU936.h"
#include "types.h"

struct UnkEraseElem_l61c428 {
    char* vtable;
    base::global::CStrId id;
    u64 words[2];

    UnkEraseElem_l61c428(const UnkEraseElem_l61c428& other) : vtable(g_unk_7101a56178 + 0x10), id(other.id) {
        words[0] = other.words[0];
        words[1] = other.words[1];
    }
    // The virtual destructor (slot 1).
    void Destroy() { reinterpret_cast<void (**)(UnkEraseElem_l61c428*)>(vtable)[1](this); }
};

void fn_710061c428(base::global::CRntVector<UnkEraseElem_l61c428>* self, const u32* it) {
    using T = UnkEraseElem_l61c428;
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
