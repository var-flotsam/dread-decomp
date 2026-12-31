// CPowerUpLifeComponent unit (tools/tu_map.py, the name from reflection): reads a string from the
// stream ("s") and moves its string id into +0x3d0; always succeeds.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkTU56.h"
#include "reflected/CPowerUpLifeComponent.h"
#include "types.h"

using base::global::CStrId;

bool CPowerUpLifeComponent_ReadStrIdFromStream(char* self, void* stream) {
    char text[0x80];
    CRntFile_ReadFormat(static_cast<base::global::CRntFile*>(stream), "s", text);
    reinterpret_cast<CPowerUpLifeComponent*>(self)->linked_entity_name.ReleaseAndTake(CStrId(text, true));
    return true;
}
