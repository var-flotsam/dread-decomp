// Unit 1442 (tools/tu_map.py, no name hint): rebuilds the object's entry list (fn_710096cdec without
// its flag), runs the entry pass over the list at +0xb48 (fn_710096d788, with a cleared u64 and a
// scratch u32, flag set) and finishes with fn_710096b8fc.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkObject_0x100.h"
#include "game/UnkTU1442.h"
#include "types.h"

struct UnkUnit1442_b50 {
    u8 pad_0x0[0xb48];
    UnkObject_0x100 field_0xb48;
};

static inline void RunPass(char* self) {
    u32 out;
    u64 a = 0;
    fn_710096d788(self, &a, reinterpret_cast<char*>(&reinterpret_cast<UnkUnit1442_b50*>(self)->field_0xb48), &out, true);
}

void fn_710096daa8(char* self) {
    fn_710096cdec(self, false);
    RunPass(self);
    fn_710096b8fc(self);
}
