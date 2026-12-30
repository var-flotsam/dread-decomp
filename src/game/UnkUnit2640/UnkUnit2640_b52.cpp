// Unit 2640 (tools/tu_map.py; no reflected class).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "game/UnkIdPair_7101005d8c.h"
#include "game/UnkTU2640.h"

struct UnkIdPairRecord_b52;

// The record's destructor: the object, then the ids in reverse order.
void fn_7101005d8c(UnkIdPairRecord_b52* record) {
    auto* self = reinterpret_cast<UnkIdPair_7101005d8c*>(record);
    fn_7100ffaa88(self->field_0x10);
    self->id_0x8.~UnkStrIdMemberOf();
    self->id_0x0.~UnkStrIdMemberOf();
}
