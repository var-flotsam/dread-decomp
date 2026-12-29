// CKraidAcidBlobsAttack unit (tools/tu_map.py): copy constructors of layered attack classes (three
// vtables stored in turn, each layer's fields copied), shaped like fn_71003e14c0
// (src/game/CBigFistAttack/fn_71003e14c0.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAttack.h"
#include "reflected/CKraidAcidBlobsAttack.h"
#include "types.h"

extern void* g_unk_7101a53b28[];
extern void* g_unk_7101a53a30[];

static inline void CopyLayers_kab(char* self, const char* other) {
    auto* attack = reinterpret_cast<CKraidAcidBlobsAttack*>(self);
    auto* source = reinterpret_cast<const CKraidAcidBlobsAttack*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    __builtin_memcpy(&attack->owner, &source->owner, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a53b28[2];
    __builtin_memcpy(&attack->kraid_char_class, &source->kraid_char_class, 8);
    *reinterpret_cast<void***>(self) = &g_unk_7101a53a30[2];
    __builtin_memcpy(&attack->kraid_acid_blobs_char_class, &source->kraid_acid_blobs_char_class, 28);
}

// Two identical copies of the same copy constructor.
void fn_71005f1ab8(char* self, const char* other) { CopyLayers_kab(self, other); }
void fn_71005f1b1c(char* self, const char* other) { CopyLayers_kab(self, other); }
