// CPickableItemComponent's unit (tools/tu_map.py), fn_71009cf870: after the base read (fn_710024fc0c), when the
// file has data left, reads a string, a u32 and a string and drops them (an older format's fields).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntFile.h"
#include "game/CActorComponent.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CRntFile;

struct UnkPickableItem_A4_b76;

void CPickableItemComponent_ReadBaseAndSkipTrailingFields(UnkPickableItem_A4_b76* self, CRntFile* file) {
    fn_710024fc0c(self, file);
    if (file->position < file->size) {
        char first[0x200] = {};
        char second[0x200] = {};
        u32 value = 0;
        fn_710007ca94(file, first);
        CRntFile_Read(file, &value, 4, 1);
        fn_710007ca94(file, second);
    }
}
