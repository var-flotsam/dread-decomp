// Copy constructor of a polymorphic record of seven string ids. fn_7100968b6c is an identical
// copy.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/UnkCopiedStrId_7100968a84.h"
#include "types.h"

struct UnkIdRecord {
    virtual void vf0();
    UnkCopiedStrId_7100968a84 field_0x8;
    UnkCopiedStrId_7100968a84 field_0x10;
    UnkCopiedStrId_7100968a84 field_0x18;
    UnkCopiedStrId_7100968a84 field_0x20;
    UnkCopiedStrId_7100968a84 field_0x28;
    UnkCopiedStrId_7100968a84 field_0x30;
    UnkCopiedStrId_7100968a84 field_0x38;

    UnkIdRecord(const UnkIdRecord& other) = default;
};

static inline void CopyRecord(UnkIdRecord* self, const UnkIdRecord* other) {
    new (self) UnkIdRecord(*other);
}

void fn_7100968a84(UnkIdRecord* self, const UnkIdRecord* other) {
    CopyRecord(self, other);
}

void fn_7100968b6c(UnkIdRecord* self, const UnkIdRecord* other) {
    CopyRecord(self, other);
}
