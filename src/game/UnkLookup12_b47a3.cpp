// Unit 0x71010bee20 (tools/tu_map.py, no name hint): finds an entry by key through fn_71010c1050 and copies
// its 12-byte value out, returning whether it was found.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/lua_lib.h"
#include "types.h"

struct UnkTriple_b47a3 {
    u32 v[3];
};

bool fn_71010bee90(char* self, UnkTriple_b47a3* out, u32 key) {
    UnkTriple_b47a3* found = reinterpret_cast<UnkTriple_b47a3*>(fn_71010c1050(self, key));
    if (!found)
        return false;
    out->v[0] = found->v[0];
    out->v[1] = found->v[1];
    out->v[2] = found->v[2];
    return true;
}
