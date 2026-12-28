// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0x58 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"
#include "reflected/CChozoCommanderGroundAttack.h"

class CCharClassChozoCommanderSentenceSphereAttack;

struct UnkRecord_43b0f4 : CChozoCommanderGroundAttack {
    CCharClassChozoCommanderSentenceSphereAttack* field_0x50;
    WeakHandle* field_0x58;
    bool field_0x60;
};

UnkRecord_43b0f4* fn_710043b0f4(UnkRecord_43b0f4* self, const UnkRecord_43b0f4* other) {
    self->CChozoCommanderGroundAttack::operator=(*other);
    self->field_0x50 = other->field_0x50;
    if (self != other)
        CopyWeakRef(&self->field_0x58, other->field_0x58);
    self->field_0x60 = other->field_0x60;
    return self;
}
