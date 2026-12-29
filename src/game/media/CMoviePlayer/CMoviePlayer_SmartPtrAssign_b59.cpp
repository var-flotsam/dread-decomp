// media::CMoviePlayer's unit: slot 0xf8 of the reflected base::global::CSmartPtr<media::CMoviePlayer>
// pointer type (src/reflection/media_CMoviePlayer.cpp): assigns the pointer a typed pointer holds
// (+0x8) to the smart pointer. The object keeps an intrusive count at +0x8 and is destroyed through
// vtable slot 2 when it reaches zero.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRefObj.h"
#include "types.h"

struct UnkMoviePlayerTypedPtr_b59 {
    void* type;
    UnkRefObj* ptr;
};

struct UnkMoviePlayerSmartPtr_b59 {
    UnkRefObj* ptr;

    void Assign(UnkRefObj* p) {
        if (ptr == p)
            return;
        if (p)
            __atomic_fetch_add(&p->ref_count, 1, __ATOMIC_ACQ_REL);
        UnkRefObj* old = ptr;
        if (old) {
            __atomic_fetch_sub(&old->ref_count, 1, __ATOMIC_ACQ_REL);
            if (__atomic_load_n(&old->ref_count, __ATOMIC_ACQUIRE) == 0)
                old->vf_0x10();
        }
        ptr = p;
    }
};

void fn_710021e198(void* self, const void* value) {
    static_cast<UnkMoviePlayerSmartPtr_b59*>(self)->Assign(static_cast<const UnkMoviePlayerTypedPtr_b59*>(value)->ptr);
}
