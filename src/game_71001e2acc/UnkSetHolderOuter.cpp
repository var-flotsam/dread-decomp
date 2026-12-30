// The set holder of fn_7100db31a8 (src/game_71001e2acc/fn_71002f7850.cpp) as the second base of an
// object, at +0x8: its destructors entered with the holder's address (complete: fn_7100db2468;
// deleting, which frees the whole object: fn_7100db2514). Restore the holder's vtable, clear the
// set (fn_7100db3200) and free its storage.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkArrayObject_71002f7850.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU2542.h"
#include "types.h"

extern char unk_7101aa93e8[];

struct UnkSetHolderInner;

struct UnkSetHolderOuterHead {
    u64 field_0x0;
};

struct UnkSetHolderOuter : UnkSetHolderOuterHead, UnkArrayObject_71002f7850 {};

inline UnkSetHolderOuter* OuterOf(UnkArrayObject_71002f7850* self) {
    return &static_cast<UnkSetHolderOuter&>(*self);
}

template <bool ResetCapacity>
inline void DestroyHolder(UnkArrayObject_71002f7850* self, UnkSetHolderOuter* o) {
    self->vtable = unk_7101aa93e8 + 0x10;
    fn_7100db3200(&self->data);
    if (void* data = self->data) {
        o->count = 0;
        o->allocator->Free(data);
        if (ResetCapacity)
            o->capacity = 0;
    }
}

void fn_7100db2468(UnkSetHolderInner* holder) {
    auto* self = reinterpret_cast<UnkArrayObject_71002f7850*>(holder);
    UnkSetHolderOuter* o = OuterOf(self);
    asm("" : "+r"(o));
    DestroyHolder<true>(self, o);
}

void fn_7100db2514(UnkSetHolderInner* holder) {
    auto* self = reinterpret_cast<UnkArrayObject_71002f7850*>(holder);
    UnkSetHolderOuter* o = OuterOf(self);
    DestroyHolder<false>(self, o);
    operator delete(o);
}
