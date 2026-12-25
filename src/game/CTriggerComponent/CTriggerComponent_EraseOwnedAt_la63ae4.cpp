// CTriggerComponent unit: erases the owned trigger entry an index iterator names from a pointer vector,
// shifting later entries down.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CTriggerComponent.h"
#include "types.h"

struct UnkTriggerOwned_b56;

struct UnkOwnedPtr_la63ae4 {
    UnkTriggerOwned_b56* p;
};

static inline void MoveOwned_la63ae4(UnkOwnedPtr_la63ae4* dst, UnkOwnedPtr_la63ae4* src) {
    UnkTriggerOwned_b56* p = src->p;
    src->p = nullptr;
    dst->p = p;
}

static inline void DestroyOwned_la63ae4(UnkOwnedPtr_la63ae4* o) {
    UnkTriggerOwned_b56* p = o->p;
    UnkTriggerOwned_b56* null = nullptr;
    o->p = null;
    if (p) {
        fn_7100a632e8(p);
        fn_7100083c00(p);
    }
}

template <typename T, void (*Move)(T*, T*), void (*Destroy)(T*)>
static inline void EraseAt_la63ae4(base::global::CRntVector<T>* self, u32 index) {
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

void fn_7100a63ae4(base::global::CRntVector<UnkOwnedPtr_la63ae4>* self, const u32* it) {
    EraseAt_la63ae4<UnkOwnedPtr_la63ae4, MoveOwned_la63ae4, DestroyOwned_la63ae4>(self, *it);
}
