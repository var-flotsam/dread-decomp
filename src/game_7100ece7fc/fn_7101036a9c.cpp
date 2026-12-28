// Default constructor of the 16-slot table of path-id list pairs (the copy constructor is
// fn_710103c4e8): every list is empty, growth step 10, allocator flags 0xf.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"
#include "game/UnkPathIdTable_710103c4e8.h"
#include "types.h"

using base::global::CFilePathStrId;

void fn_7101036a9c(UnkPathIdTable_710103c4e8* self) {
    new (&self->slots[0]) UnkPathIdListPair_710103a240;
    new (&self->slots[1]) UnkPathIdListPair_710103a240;
    new (&self->slots[2]) UnkPathIdListPair_710103a240;
    new (&self->slots[3]) UnkPathIdListPair_710103a240;
    new (&self->slots[4]) UnkPathIdListPair_710103a240;
    new (&self->slots[5]) UnkPathIdListPair_710103a240;
    new (&self->slots[6]) UnkPathIdListPair_710103a240;
    new (&self->slots[7]) UnkPathIdListPair_710103a240;
    new (&self->slots[8]) UnkPathIdListPair_710103a240;
    new (&self->slots[9]) UnkPathIdListPair_710103a240;
    new (&self->slots[10]) UnkPathIdListPair_710103a240;
    new (&self->slots[11]) UnkPathIdListPair_710103a240;
    new (&self->slots[12]) UnkPathIdListPair_710103a240;
    new (&self->slots[13]) UnkPathIdListPair_710103a240;
    new (&self->slots[14]) UnkPathIdListPair_710103a240;
    new (&self->slots[15]) UnkPathIdListPair_710103a240;
}
