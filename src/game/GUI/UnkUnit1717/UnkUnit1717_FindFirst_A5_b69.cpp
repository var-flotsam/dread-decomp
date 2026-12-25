// Unit 1717 (GUI area): two searches over a pointer vector (data at +0x8, count at +0x10) that return
// the first non-null result of a lookup on each element (fn_7100b06c00 and fn_7100b0694c), or null.
// The vector is re-read after every lookup.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "game/GUI/CDisplayObjectDef.h"
#include "types.h"

void* CDisplayObjectDef_FindDescendantByIdIgnoreCase(void* element, void* key);

struct UnkUnit1717Vector_A5_b69 {
    u8 pad_0x0[0x8];
    void** data;
    u32 count;

    void** begin() { return data; }
    void** end() { return data + count; }
};

// The elements are display object definitions and the key is a name.
void* fn_7100b774e4(UnkUnit1717Vector_A5_b69* self, void* key) {
    const base::global::CRntString& name = *static_cast<const base::global::CRntString*>(key);
    for (void** it = self->begin(); it != self->end(); ++it)
        if (void* found = fn_7100b06c00(static_cast<UnkDisplayObjectDef*>(*it), name))
            return found;
    return nullptr;
}

void* fn_7100b77554(UnkUnit1717Vector_A5_b69* self, void* key) {
    for (void** it = self->begin(); it != self->end(); ++it)
        if (void* found = CDisplayObjectDef_FindDescendantByIdIgnoreCase(*it, key))
            return found;
    return nullptr;
}
