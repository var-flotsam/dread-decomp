// sound::CSoundManager unit (tools/tu_map.py, unit 2646): erases the owned sound object an index iterator
// names from an array of owning pointers, moving the later ones down one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/sound/CSoundManager.h"
#include "types.h"

struct UnkSoundOwnedPtr_l02b1ac {
    UnkSoundOwned_b0038* ptr;
};

static inline void MoveOwned_l02b1ac(UnkSoundOwnedPtr_l02b1ac* dst, UnkSoundOwnedPtr_l02b1ac* src) {
    UnkSoundOwned_b0038* p = src->ptr;
    src->ptr = nullptr;
    dst->ptr = p;
}

static inline void DestroyOwned_l02b1ac(UnkSoundOwnedPtr_l02b1ac* o) {
    UnkSoundOwned_b0038* p = o->ptr;
    UnkSoundOwned_b0038* null = nullptr;
    o->ptr = null;
    if (p) {
        fn_710102796c(p);
        fn_7100083c00(p);
    }
}

template <typename T, void (*Move)(T*, T*), void (*Destroy)(T*)>
static inline void EraseAt_l02b1ac(base::global::CRntVector<T>* self, u32 index) {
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

void fn_710102b1ac(base::global::CRntVector<UnkSoundOwnedPtr_l02b1ac>* self, const u32* it) {
    EraseAt_l02b1ac<UnkSoundOwnedPtr_l02b1ac, MoveOwned_l02b1ac, DestroyOwned_l02b1ac>(self, *it);
}
