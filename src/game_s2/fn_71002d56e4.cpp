// Forwards a copy of *value and `flag` to fn_710070d6f8 for the object at +0x70 of each child in the array at +0xc8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/UnkParent.h"
#include "types.h"

struct UnkChild {
    u8 pad_0x0[0x70];
    void* field_0x70;
};

struct UnkUnit1134_b49a3;
void fn_710070d6f8(UnkUnit1134_b49a3* self, const u32* mask, bool set);

void fn_71002d56e4(UnkParent* self, const u32* value, bool flag) {
    UnkChild** end = self->children + self->count;
    for (UnkChild** p = self->children; p != end; ++p) {
        auto* obj = static_cast<UnkUnit1134_b49a3*>((*p)->field_0x70);
        alignas(8) u32 v = *value;
        fn_710070d6f8(obj, &v, flag);
    }
}
