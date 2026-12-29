// Move constructor of a record of two string ids, plain fields and an array: the moved-from ids
// become the empty string and the moved-from array gives up its buffer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/UnkMovedArray.h"

using base::global::StringPoolEntry;

struct UnkRecord_0x60 {
    UnkMovedStrId field_0x0;
    u32 field_0x8;
    UnkMovedStrId field_0x10;
    void* field_0x18;
    void* field_0x20;
    u32 field_0x28;
    UnkMovedArray field_0x30;
    bool field_0x58;

    UnkRecord_0x60(UnkRecord_0x60&& other) = default;
};

void fn_7100a63224(UnkRecord_0x60* self, UnkRecord_0x60* other) {
    new (self) UnkRecord_0x60(static_cast<UnkRecord_0x60&&>(*other));
}
