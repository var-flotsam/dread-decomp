// Reads one of an object's named settings from the property's stream (three keys). Other keys go
// to the base handler (fn_71010c4250).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkPropS7.h"
#include "base/global/CRntFile.h"
#include "game/UnkComponent.h"
#include "game/UnkTU56.h"

using namespace unk_prop;
using base::global::CRntFile;
using base::global::CRntString;

struct UnkObj_71011823a4 {
    u8 unk_0x0[0x40];
    u32 field_0x40;
    u32 field_0x44;
    u8 field_0x48;
    bool field_0x49;
    u8 unk_0x4a[0x6];
    CRntString field_0x50;
};

u32 fn_71011823a4(UnkObj_71011823a4* self, UnkProp* p) {
    if (Is(p, GameManagerIdTable().field_0xc28) && p->set) {
        CRntFile* file = reinterpret_cast<CRntFile*>(p->stream);
        char buf[0x200] = {};
        CRntFile_Read(file, &self->field_0x40, 4, 1);
        CRntFile_Read(file, &self->field_0x48, 1, 1);
        fn_710007ca94(file, buf);
        CRntString_AssignCString(&self->field_0x50, buf);
        return true;
    }
    if (Is(p, GameManagerIdTable().field_0x21e0) && p->set) {
        if (!self->field_0x49) {
            self->field_0x49 = true;
            self->field_0x44 = 0;
        }
        return true;
    }
    if (Is(p, GameManagerIdTable().field_0x2230) && p->set) {
        if (self->field_0x49)
            self->field_0x49 = false;
        return true;
    }
    return fn_71010c4250(reinterpret_cast<UnkBaseComponent*>(self), reinterpret_cast<UnkComponentProp*>(p));
}
