// CTriggerComponent unit (tools/tu_map.py): the copy-assignment of a record holding a weak reference
// (game_s2/WeakHandle.h) and three words.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTriggerWeakRecord.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

UnkTriggerWeakRecord& UnkTriggerWeakRecord::operator=(const UnkTriggerWeakRecord& other) {
    if (this != &other)
        CopyWeakRef(&handle, other.handle);
    field_0x8 = other.field_0x8;
    field_0xc = other.field_0xc;
    field_0x10 = other.field_0x10;
    return *this;
}
