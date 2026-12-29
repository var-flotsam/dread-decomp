// Grows an array of 0x60-byte entries to at least the given capacity, copying each entry into
// the new storage and destroying the old one (each entry owns a file-path id list and a string id).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/UnkMusicElement_7100fddcb4.h"
#include "types.h"

struct UnkEntry_0x60;

void fn_7100fddcb4(base::global::CRntVector<UnkEntry_0x60>* array, u32 n) {
    auto* v = reinterpret_cast<base::global::CRntVector<UnkMusicElement_7100fddcb4>*>(array);
    if (v->capacity < n) {
        auto* p = static_cast<UnkMusicElement_7100fddcb4*>(
            v->allocator->Allocate((u64)n * sizeof(UnkMusicElement_7100fddcb4), 8, v->flags));
        if (v->data) {
            UnkMusicElement_7100fddcb4* src = v->data;
            UnkMusicElement_7100fddcb4* dst = p;
            for (u32 i = 0; i < v->count; ++i, ++dst, ++src) {
                new (dst) UnkMusicElement_7100fddcb4(*src);
                src->~UnkMusicElement_7100fddcb4();
            }
            v->allocator->Free(v->data);
        }
        v->data = p;
        v->capacity = n;
    }
}
