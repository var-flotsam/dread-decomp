// CPowerUpLifeComponent unit (tools/tu_map.py, the name from reflection): reads a string from the
// stream ("s") and moves its string id into +0x3d0; always succeeds.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/global/CStrId.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CStrId;

bool CPowerUpLifeComponent_ReadStrIdFromStream(char* self, void* stream) {
    char text[0x80];
    CRntFile_ReadFormat(stream, "s", text);
    reinterpret_cast<CStrId*>(self + 0x3d0)->ReleaseAndTake(CStrId(text, true));
    return true;
}
