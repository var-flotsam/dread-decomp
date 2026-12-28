// Reads or writes one of an object's named settings. Unknown keys go to the base handler
// (fn_71011608b4).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkPropS7.h"

using namespace unk_prop;

struct UnkObj_7101165a40 {
    u8 unk_0x0[0x314];
    s32 field_0x314;
};

u32 CLifeComponent_ReadWriteProperty(UnkObj_7101165a40* self, UnkProp* p);

u32 fn_7101165a40(UnkObj_7101165a40* self, UnkProp* p) {
    if (!p->set && Is(p, GameManagerIdTable().field_0xcf8))
        return CRntFile_WriteFormat(p->stream, "i", self->field_0x314) != 0;
    return CLifeComponent_ReadWriteProperty(self, p);
}
