// Functions in the CCharClassCollisionComponent unit (tools/tu_map.py).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "game/CCharClassComponent.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CRntFile;
using base::global::CRntString;

struct UnkCollisionClassDef {
    u8 pad_0x0[0x58];
    CRntString field_0x58;
    bool field_0x88;
    bool field_0x89;
};

// The read: after the base, a string into +0x58 and two flags into +0x88 and +0x89.
bool CCharClassCollisionComponent_ReadFromFile(UnkCollisionClassDef* self, CRntFile* file) {
    bool result = fn_71011aced4(self, file);
    if (result) {
        const char* str;
        CRntFile_ReadCString(file, &str);
        CRntString_AssignCString(&self->field_0x58, str);
        CRntFile_Read(file, &self->field_0x88, 1, 1);
        CRntFile_Read(file, &self->field_0x89, 1, 1);
    }
    return result;
}
