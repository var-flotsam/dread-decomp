// Reads or writes one of an object's named settings. Unknown keys go to the base handler
// (fn_71010c4250).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "UnkPropS7.h"
#include "game/UnkComponent.h"
#include "game/UnkTU2704.h"

using namespace unk_prop;
using base::global::CRntString;

struct UnkObj_7101129240 {
    u8 unk_0x0[0x48];
    CStrId field_0x48;
    u8 unk_0x50[0x50];
    CStrId field_0xa0;
    CRntString field_0xa8;
    CRntString field_0xd8;
    bool field_0x108;
    u8 unk_0x109[0x7];
    s32 field_0x110;
    u8 unk_0x114[0x274];
    s32 field_0x388;
};

u32 fn_7101129240(UnkObj_7101129240* self, UnkProp* p) {
    if (!p->set && Is(p, GameManagerIdTable().field_0x1758))
        return CRntFile_WriteFormat(p->stream, "i", self->field_0x110) != 0;
    if (p->set && Is(p, GameManagerIdTable().field_0x1758))
        return CRntFile_ReadFormat(reinterpret_cast<base::global::CRntFile*>(p->stream), "i", &self->field_0x110) != 0;
    if (!p->set && Is(p, GameManagerIdTable().field_0x19c0))
        return CRntFile_WriteFormat(p->stream, "i", self->field_0x388) != 0;
    if (p->set && Is(p, GameManagerIdTable().field_0x19c0))
        return CRntFile_ReadFormat(reinterpret_cast<base::global::CRntFile*>(p->stream), "i", &self->field_0x388) != 0;
    if (Is(p, GameManagerIdTable().field_0xaa8) && p->set) {
        char buf[0x80];
        CRntFile_ReadFormat(reinterpret_cast<base::global::CRntFile*>(p->stream), "s", buf);
        CStrId id(buf, true);
        self->field_0x48 = id;
        return true;
    }
    if (Is(p, GameManagerIdTable().field_0x21c8) && p->set) {
        char buf[0x80];
        CRntFile_ReadFormat(reinterpret_cast<base::global::CRntFile*>(p->stream), "s", buf);
        self->field_0xa0.ReleaseAndTake(base::global::CStrId(buf, true));
        return true;
    }
    if (Is(p, GameManagerIdTable().field_0x2148) && p->set) {
        bool value;
        CRntFile_ReadFormat(reinterpret_cast<base::global::CRntFile*>(p->stream), "b", &value);
        self->field_0x108 = value;
        return true;
    }
    if (Is(p, GameManagerIdTable().field_0x1a80) && p->set) {
        char buf[0x80];
        CRntFile_ReadFormat(reinterpret_cast<base::global::CRntFile*>(p->stream), "s", buf);
        CRntString_AssignCString(&self->field_0xa8, buf);
        return true;
    }
    if (Is(p, GameManagerIdTable().field_0x1ad8) && p->set) {
        char buf[0x80];
        CRntFile_ReadFormat(reinterpret_cast<base::global::CRntFile*>(p->stream), "s", buf);
        CRntString_AssignCString(&self->field_0xd8, buf);
        return true;
    }
    if (Is(p, GameManagerIdTable().field_0x1178) && p->set) {
        fn_7101129b08(self, false);
        return true;
    }
    // The base handler takes the component and the property record: the object's first 0x40
    // bytes are the component, UnkProp is the record.
    return fn_71010c4250(reinterpret_cast<UnkBaseComponent*>(self), reinterpret_cast<UnkComponentProp*>(p));
}
