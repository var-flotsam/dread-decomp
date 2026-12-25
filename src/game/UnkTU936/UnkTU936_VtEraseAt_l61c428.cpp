// UnkTU936: reflected collection erase slot over a base::global::CRntVector of 0x20-byte polymorphic
// {vtable, string id, 16-byte value} elements: destroy the entry an index names, then move each later
// entry down one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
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

static inline void EraseAt_l61c428(base::global::CRntVector<UnkEraseElem_l61c428>* self, u32 index) {
    if (index >= self->count)
        return;
    self->data[index].Destroy();
    for (u64 i = index; i < self->count - 1; ++i) {
        UnkEraseElem_l61c428* src = &self->data[i] + 1;
        new (src - 1) UnkEraseElem_l61c428(*src);
        (&self->data[i] + 1)->Destroy();
    }
    self->count = self->count - 1;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710061c428(base::global::CRntVector<UnkEraseElem_l61c428>* self, const u32* it) {
    UnkEraseElem_l61c428* base = reinterpret_cast<UnkEraseElem_l61c428*>(self);
    u64 offset = (u64)*it * sizeof(UnkEraseElem_l61c428);
    UnkEraseElem_l61c428* p = reinterpret_cast<UnkEraseElem_l61c428*>(reinterpret_cast<char*>(base) + offset);
    EraseAt_l61c428(self, (u32)(p - base));
}
