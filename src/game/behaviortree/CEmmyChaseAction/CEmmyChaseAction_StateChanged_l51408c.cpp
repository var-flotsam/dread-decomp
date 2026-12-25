// behaviortree::CEmmyChaseAction (unit 801): movement callback; on a state change from 4 to 1,
// restarts the chase (fn_710051327c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/behaviortree/CEmmyChaseAction.h"
#include "types.h"

struct UnkEmmyChaseAction_l511be4;
struct UnkEmmyChaseAction3_ovb0001;

void fn_710051408c(UnkEmmyChaseAction_l511be4* self, s32 from, s32 to) {
    if (from != to) {
        if (from == 4 && to == 1)
            fn_710051327c(reinterpret_cast<UnkEmmyChaseAction3_ovb0001*>(self));
    }
}
