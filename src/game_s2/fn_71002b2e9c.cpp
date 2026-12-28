// Default constructor of a record: a null head, the default string id, an unset index, a sub-object and
// two growable arrays (growth step 10, flags 0x57), followed by cleared state words.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/global/CStrId.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::global::CStrId;

struct UnkElem_2b2e9c {
    u8 bytes[8];
};

struct UnkRecord_2b2e9c {
    u64 field_0x0;
    CStrId field_0x8;
    s32 field_0x10;
    u8 pad_0x14[4];
    u8 field_0x18[0xb0];  // the sub-object fn_710002f4e4 constructs
    base::global::CRntVector<UnkElem_2b2e9c> field_0xc8;
    base::global::CRntVector<UnkElem_2b2e9c> field_0xf0;
    u64 field_0x118;
    u64 field_0x120;
    u8 pad_0x128[0xc0];
    u16 field_0x1e8;
    u8 field_0x1ea;
    u8 pad_0x1eb;
    u16 field_0x1ec;
    u8 field_0x1ee;
    u8 pad_0x1ef;
    u64 field_0x1f0;
    u64 field_0x1f8;
    u64 field_0x200;
};

void fn_71002b2e9c(UnkRecord_2b2e9c* self) {
    self->field_0x0 = 0;
    new (&self->field_0x8) CStrId(base::global::CStrId::Empty());
    self->field_0x10 = -1;
    fn_710002f4e4(self->field_0x18);
    new (&self->field_0xc8) base::global::CRntVector<UnkElem_2b2e9c>(0x57);
    new (&self->field_0xf0) base::global::CRntVector<UnkElem_2b2e9c>(0x57);
    self->field_0x118 = 0;
    self->field_0x120 = 0;
    self->field_0x1e8 = 0;
    self->field_0x1ea = 0;
    self->field_0x1ec = 0;
    self->field_0x1ee = 0xff;
    self->field_0x1f0 = 0;
    self->field_0x1f8 = 0;
    self->field_0x200 = 0;
}
