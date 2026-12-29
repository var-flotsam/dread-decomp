// nn::atk unit: checks the main object and every object in its list with fn_71012068bc; true when all pass.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAtkListLink_b0148.h"
#include "game/UnkTU2772.h"
#include "types.h"

struct UnkAtkCheckNode : UnkAtkListLink_b0148 {
    u8 pad_0x10[8];
    UnkAtkChecked* object;  // 0x18
};

struct UnkAtkCheckOwner {
    UnkAtkChecked* main;
    u8 pad_0x8[8];
    UnkAtkListLink_b0148 list;  // 0x10

    bool AllListedOk() {
        bool ok = true;
        for (UnkAtkListLink_b0148* link = list.next; &list != link; link = link->next)
            ok &= fn_71012068bc(static_cast<UnkAtkCheckNode*>(link)->object);
        return ok;
    }
};

bool fn_7101211328(UnkAtkCheckOwner* self) {
    if (!self->main)
        return false;
    bool mainOk = fn_71012068bc(self->main);
    return mainOk & self->AllListedOk();
}
