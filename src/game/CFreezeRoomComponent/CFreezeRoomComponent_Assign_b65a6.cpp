// CFreezeRoomComponent's unit: four assignments of 0x1c-byte values (seven words), each its
// own type in the original.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkFreezeRoomValue_b65a6 {
    u32 words[7];
};

void fn_7100a24458(UnkFreezeRoomValue_b65a6* self, const UnkFreezeRoomValue_b65a6* other) { *self = *other; }
void fn_7100a24474(UnkFreezeRoomValue_b65a6* self, const UnkFreezeRoomValue_b65a6* other) { *self = *other; }
void fn_7100a2450c(UnkFreezeRoomValue_b65a6* self, const UnkFreezeRoomValue_b65a6* other) { *self = *other; }
void fn_7100a24528(UnkFreezeRoomValue_b65a6* self, const UnkFreezeRoomValue_b65a6* other) { *self = *other; }
