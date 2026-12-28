// CFXPool::CDefinition's unit (tools/tu_map.py): erases the file-path entry (an id and a word, 0x10 bytes) at an
// index of the definition's array, moving the later entries down.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkFXPathEntry_l04fe30 {
    CFilePathStrId path;
    u64 field_0x8;

    // The take into a slot that holds no entry yet; `other` keeps the empty id.
    static void MoveConstruct(UnkFXPathEntry_l04fe30* slot, UnkFXPathEntry_l04fe30& other) {
        CFilePathStrId::MoveConstruct(&slot->path, other.path);
        slot->field_0x8 = other.field_0x8;
    }
};

void fn_710104fe30(base::global::CRntVector<UnkFXPathEntry_l04fe30>* self, u32 index) {
    if (index < self->count) {
        self->data[index].~UnkFXPathEntry_l04fe30();
        for (u32 i = index; i < self->count - 1; ++i) {
            UnkFXPathEntry_l04fe30* entry = &self->data[i];
            UnkFXPathEntry_l04fe30::MoveConstruct(entry, entry[1]);
            (&self->data[i])[1].~UnkFXPathEntry_l04fe30();
        }
        self->count = self->count - 1;
    }
}
