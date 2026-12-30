#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game_s2/UnkRefPtr.h"
#include "types.h"

struct UnkOpticHandlePtr_ovb0059;
void fn_710031d904(base::global::CRntVector<UnkOpticHandlePtr_ovb0059>* self,
                   const base::global::CRntVector<UnkOpticHandlePtr_ovb0059>* other);

// A CRntVector of counted references, copied by the out-of-line copy constructor.
struct UnkVector_710031d904 {
    typedef base::global::CRntVector<UnkRefPtr> Vector;

    alignas(Vector) u8 storage[sizeof(Vector)];

    Vector& Get() { return *reinterpret_cast<Vector*>(storage); }

    explicit UnkVector_710031d904(const Vector& other) {
        fn_710031d904(reinterpret_cast<base::global::CRntVector<UnkOpticHandlePtr_ovb0059>*>(storage),
                      reinterpret_cast<const base::global::CRntVector<UnkOpticHandlePtr_ovb0059>*>(&other));
    }
    ~UnkVector_710031d904() { Get().Free(); }
};
