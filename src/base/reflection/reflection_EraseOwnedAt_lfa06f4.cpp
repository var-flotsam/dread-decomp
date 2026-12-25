// base::reflection (unit 2609): erases the owned entry an index iterator names from a pointer vector,
// shifting later entries down.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkTU2577.h"
#include "types.h"

struct UnkNamedIds;

struct UnkOwnedPtr_lfa06f4 {
    UnkNamedIds* p;
};

static inline void MoveOwned_lfa06f4(UnkOwnedPtr_lfa06f4* dst, UnkOwnedPtr_lfa06f4* src) {
    UnkNamedIds* p = src->p;
    src->p = nullptr;
    dst->p = p;
}

static inline void DestroyOwned_lfa06f4(UnkOwnedPtr_lfa06f4* o) {
    UnkNamedIds* p = o->p;
    UnkNamedIds* null = nullptr;
    o->p = null;
    if (p) {
        fn_7100ef1e1c(p);
        fn_7100083c00(p);
    }
}

template <typename T, void (*Move)(T*, T*), void (*Destroy)(T*)>
static inline void EraseAt_lfa06f4(base::global::CRntVector<T>* self, u32 index) {
    if (index >= self->count)
        return;
    Destroy(&self->data[index]);
    for (u32 i = index; i < self->count - 1; ++i) {
        T* src = &self->data[i] + 1;
        Move(src - 1, src);
        Destroy(&self->data[i] + 1);
    }
    self->count = self->count - 1;
}

void fn_7100fa06f4(base::global::CRntVector<UnkOwnedPtr_lfa06f4>* self, const u32* it) {
    EraseAt_lfa06f4<UnkOwnedPtr_lfa06f4, MoveOwned_lfa06f4, DestroyOwned_lfa06f4>(self, *it);
}
