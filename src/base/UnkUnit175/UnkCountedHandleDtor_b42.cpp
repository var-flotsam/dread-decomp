// The destructor of a handle holding a counted resource (base/core/CAsset.h), one copy per
// unit: the system fonts' unit registers the first with __cxa_atexit for its two font handles
// (src/game_s1/fn_71001545d0.cpp); the others are CPlaythrough's and CPlaythroughDef's reflected
// destructors. Drops the reference, freeing the resource when it was the last.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "types.h"

struct UnkCountedHandle_b42a1 {
    base::core::CAsset* ptr;

    void Release() {
        if (base::core::CAsset* p = ptr) {
            if (--p->ref_count == 0)
                fn_710001737c(p);
        }
    }
};

// The first's signature as src/game_s1/fn_71001545d0.cpp declares it.
void ReleaseCountedResourceHandle(void* handle) { static_cast<UnkCountedHandle_b42a1*>(handle)->Release(); }
void fn_71002ed208(UnkCountedHandle_b42a1* self) { self->Release(); }
void fn_71002f4200(UnkCountedHandle_b42a1* self) { self->Release(); }
