// Functions in the CCharClassCollisionComponent unit (tools/tu_map.py).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "game/CCharClassComponent.h"
#include "game/UnkCharClassCollision_ovb0107.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CRntFile;

struct UnkCollisionClassDef : UnkCharClassCollision_ovb0107 {};

// The read: after the base, a string into +0x58 and two flags into +0x88 and +0x89.
bool CCharClassCollisionComponent_ReadFromFile(UnkCollisionClassDef* self, CRntFile* file) {
    bool result = fn_71011aced4(self, file);
    if (result) {
        const char* str;
        CRntFile_ReadCString(file, &str);
        CRntString_AssignCString(&self->path, str);
        CRntFile_Read(file, &self->active, 1, 1);
        CRntFile_Read(file, &self->field_0x89, 1, 1);
    }
    return result;
}
