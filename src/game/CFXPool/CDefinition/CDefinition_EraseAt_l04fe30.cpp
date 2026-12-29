// CFXPool::CDefinition's unit (tools/tu_map.py): erases the file-path entry (an id and a word, 0x10 bytes) at an
// index of the definition's array, moving the later entries down.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkFXPathEntry_b0068.h"
#include "types.h"

struct UnkFXPathEntry_l04fe30;

void fn_710104fe30(base::global::CRntVector<UnkFXPathEntry_l04fe30>* entries, u32 index) {
    auto* self = reinterpret_cast<base::global::CRntVector<UnkFXPathEntry_b0068>*>(entries);
    if (index < self->count) {
        self->data[index].~UnkFXPathEntry_b0068();
        for (u32 i = index; i < self->count - 1; ++i) {
            UnkFXPathEntry_b0068* entry = &self->data[i];
            UnkFXPathEntry_b0068::MoveConstruct(entry, entry[1]);
            (&self->data[i])[1].~UnkFXPathEntry_b0068();
        }
        self->count = self->count - 1;
    }
}
