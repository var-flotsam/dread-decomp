// Copy and move constructors of a record holding three string ids (taken over by the move,
// leaving the pool's empty string), plain values, a string copied or moved out of line
// (fn_710007ea60, fn_710007eab4) and a string with 0x20 bytes of inline storage (always copied).
// Also a word/record pair's constructors.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/UnkTwoStepStrId.h"
#include "game/UnkRecord118_leae14c.h"
#include "types.h"

using UnkCopiedRecord = UnkRecord118_leae14c;
using UnkMovedRecord = UnkRecord118T_leae14c<UnkMovedStrId>;

void fn_7100eac378(void* self, const void* other) {
    new (self) UnkCopiedRecord(*static_cast<const UnkCopiedRecord*>(other));
}
void fn_7100eac4c8(void* self, void* other) {
    new (self) UnkMovedRecord(static_cast<UnkMovedRecord&&>(*static_cast<UnkMovedRecord*>(other)));
}

struct UnkWordRecordPair {
    u32 key;
    UnkCopiedRecord value;
};

void fn_7100ead774(UnkWordRecordPair* self, const UnkWordRecordPair* other) {
    self->key = other->key;
    new (&self->value) UnkCopiedRecord(other->value);
}
void fn_7100ead8d4(UnkWordRecordPair* self, const u32* key, const UnkCopiedRecord* value) {
    self->key = *key;
    new (&self->value) UnkCopiedRecord(*value);
}
